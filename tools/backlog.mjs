#!/usr/bin/env node
// No dependencies. Read active tickets by default; archive detail only for show/sync/check/save.
// save: one board edit as JSON on stdin; the only writer besides sync. BACKLOG_ROOT overrides the repo root (tests).
import fs from 'node:fs';
import vm from 'node:vm';
import path from 'node:path';
import crypto from 'node:crypto';
import { fileURLToPath } from 'node:url';
const root = process.env.BACKLOG_ROOT || path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const files = ['matching-roadmap', 'tech-debt', 'port-backlog', 'research-backlog'];
const command = process.argv[2] || 'list';
const arg = process.argv[3];
if (!['list', 'show', 'sync', 'check', 'save'].includes(command)) throw Error('Usage: node tools/backlog.mjs [list [backlog-key] | show ID | sync | check | save < edit.json]');
const activePath = file => path.join(root, 'docs', file+'.js');
const archivePath = file => path.join(root, 'docs/archive', file+'-done.js');
const hash = text => crypto.createHash('sha256').update(text).digest('hex');
const records = files.map(file => {
  const text = fs.readFileSync(activePath(file), 'utf8');
  const context = {window:{}};
  vm.runInNewContext(text, context);
  const [key, entry] = Object.entries(context.window.BACKLOGS)[0];
  return {file, key, entry, hash: hash(text)};
});
const loadArchive = ({file, key}) => {
  const context = {window:{}};
  if (fs.existsSync(archivePath(file))) vm.runInNewContext(fs.readFileSync(archivePath(file),'utf8'),context);
  return context.window.BACKLOG_ARCHIVES?.[key] || [];
};
const activeText = (key, entry) => '// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.\n// Complete a ticket here, then run: node tools/backlog.mjs sync\n(window.BACKLOGS ||= {})['+JSON.stringify(key)+'] = '+JSON.stringify(entry,null,1)+';\n';
// Shared schema (TD-098): every backlog has these columns and sizes; tickets use only FIELDS,
// with REQUIRED always present, depends/read as lists and status/phase/size from the backlog's own data.
const COLUMNS = ['Backlog', 'Ready', 'In progress', 'Blocked', 'Done', "Won't fix"];
const SIZES = ['XS', 'S', 'M', 'L', 'XL'];
const FIELDS = ['id', 'order', 'phase', 'size', 'status', 'depends', 'row', 'read', 'title', 'description', 'done_when', 'note', 'category', 'origin'];
const REQUIRED = FIELDS.slice(0, 11);
const schema = (key, data, items) => {
  if (JSON.stringify(data.columns)!==JSON.stringify(COLUMNS)) throw Error(key+': columns must be '+COLUMNS.join(', '));
  if (JSON.stringify(Object.keys(data.sizes))!==JSON.stringify(SIZES)) throw Error(key+': sizes must be '+SIZES.join(', '));
  const phases = new Set(data.phases.map(p=>p.id));
  for (const item of items) {
    const extra = Object.keys(item).filter(f=>!FIELDS.includes(f)), missing = REQUIRED.filter(f=>!(f in item));
    if (extra.length || missing.length) throw Error(item.id+': '+[extra.length&&'unknown field '+extra, missing.length&&'missing '+missing].filter(Boolean).join('; '));
    if (!Array.isArray(item.depends) || !Array.isArray(item.read)) throw Error(item.id+': depends and read must be lists');
    if (!COLUMNS.includes(item.status) || !phases.has(item.phase) || !SIZES.includes(item.size)) throw Error(item.id+': bad status, phase or size');
    if (typeof item.order!=='number' || typeof item.title!=='string' || !item.title) throw Error(item.id+': needs a numeric order and a title');
  }
};
// Fields in schema order, so files stay uniform whichever way a ticket was written.
const ordered = item => Object.fromEntries([...FIELDS.filter(f=>f in item).map(f=>[f,item[f]]), ...Object.entries(item).filter(([f])=>!FIELDS.includes(f))]);
const validate = all => {
  const byId = new Map();
  for (const item of all) { if(byId.has(item.id)) throw Error('Duplicate ID '+item.id); byId.set(item.id,item); }
  for (const item of all) for (const dependency of item.depends||[]) if(!byId.has(dependency)) throw Error(item.id+': missing dependency '+dependency);
};
const terminal = item => ['Done', "Won't fix"].includes(item.status);
if (['sync', 'check'].includes(command)) {
  const all = [], writes = [];
  for (const record of records) {
    const {file, key, entry} = record;
    const archived = loadArchive(record);
    const moved = entry.data.activities.filter(terminal);
    const archive = [...archived, ...moved].sort((a,b)=>a.order-b.order);
    const active = entry.data.activities.filter(item=>!terminal(item));
    const ids = archive.filter(item=>item.status==='Done').map(item=>item.id).sort();
    schema(key, entry.data, [...active, ...archive]);
    if (command==='check' && (moved.length || JSON.stringify(ids)!==JSON.stringify(entry.data.completed_ids))) throw Error(file+': run sync');
    entry.data.activities = active;
    entry.data.completed_ids = ids;
    entry.archive = 'archive/'+file+'-done.js';
    all.push(...active,...archive);
    writes.push([archivePath(file), '// Completed/closed tickets. Load only for historical detail. Generated by tools/backlog.mjs sync.\n(window.BACKLOG_ARCHIVES ||= {})['+JSON.stringify(key)+'] = '+JSON.stringify(archive,null,1)+';\n']);
    writes.push([activePath(file), activeText(key, entry)]);
    console.log(`${key}: ${active.length} active, ${archive.length} archived`);
  }
  validate(all);
  if(command==='sync') for(const [file,content] of writes) fs.writeFileSync(file,content);
} else if (command==='save') {
  // Edit: {backlog, base (sha256 of the active file as loaded), op: 'upsert', item: {id, ...fields}}
  //    or {backlog, base, op: 'reorder', ids: [...]} (the listed tickets take their own order values, sorted, in list order).
  // Exit 3 = stale base (file changed on disk), 2 = invalid edit; nothing is written on either. Done/Won't fix archiving stays with sync.
  const fail = (code, error) => { process.stderr.write(JSON.stringify({code, error})+'\n'); process.exit(code==='stale'?3:2); };
  let edit;
  try { edit = JSON.parse(fs.readFileSync(0,'utf8')); } catch { fail('invalid', 'stdin is not JSON'); }
  const record = records.find(r=>r.key===edit.backlog);
  if (!record) fail('invalid', 'Unknown backlog '+edit.backlog);
  if (edit.base !== record.hash) fail('stale', record.file+'.js changed on disk; reload');
  const {data} = record.entry;
  const archives = records.map(r=>[r, loadArchive(r)]);
  try {
    if (edit.op==='upsert') {
      const fields = edit.item || {};
      if (typeof fields.id!=='string' || !fields.id) throw Error('item.id required');
      const index = data.activities.findIndex(item=>item.id===fields.id);
      if (index>=0) data.activities[index] = ordered({...data.activities[index], ...fields});
      else {
        const orders = [...data.activities, ...archives.find(([r])=>r===record)[1]].map(item=>item.order);
        data.activities.push(ordered({order: Math.max(0, ...orders)+1, phase: data.phases[0].id, size: 'S', status: data.columns[0],
          depends: [], row: '', read: [], title: '', description: '', done_when: '', ...fields}));
      }
    } else if (edit.op==='reorder') {
      const ids = edit.ids || [];
      const items = ids.map(id=>data.activities.find(item=>item.id===id) || (()=>{ throw Error('Unknown active ticket '+id); })());
      if (new Set(ids).size!==ids.length) throw Error('Duplicate ID in reorder');
      const orders = items.map(item=>item.order).sort((a,b)=>a-b);
      items.forEach((item,i)=>{ item.order = orders[i]; });
      data.activities.sort((a,b)=>a.order-b.order);
    } else throw Error('Unknown op '+edit.op);
    schema(record.key, data, data.activities);
    validate([...records.flatMap(r=>r.entry.data.activities), ...archives.flatMap(([,a])=>a)]);
  } catch (error) { fail('invalid', error.message); }
  const text = activeText(record.key, record.entry);
  fs.writeFileSync(activePath(record.file), text);
  console.log(JSON.stringify({ok: true, hash: hash(text)}));
} else if (command==='show') {
  if(!arg) throw Error('show requires a ticket ID');
  let item = records.flatMap(r=>r.entry.data.activities).find(item=>item.id===arg);
  if(!item) for(const record of records) {
    item=loadArchive(record).find(item=>item.id===arg);
    if(item) break;
  }
  if(!item) throw Error('Unknown ticket '+arg);
  console.log(JSON.stringify(item,null,2));
} else {
  if(arg && !records.some(r=>r.key===arg)) throw Error('Unknown backlog '+arg);
  const done=new Set(records.flatMap(r=>r.entry.data.completed_ids||[]));
  for(const {key,entry} of records.filter(r=>!arg||r.key===arg)) {
    for(const item of [...entry.data.activities].sort((a,b)=>a.order-b.order)) {
      const pending=(item.depends||[]).filter(id=>!done.has(id));
      console.log(`${key}\t${item.id}\t${item.status}\t${pending.length?'waiting: '+pending.join(', '):'dependencies done'}\t${item.title}`);
    }
  }
}
