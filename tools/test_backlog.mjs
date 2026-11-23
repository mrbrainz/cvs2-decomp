#!/usr/bin/env node
// Tests for tools/backlog.mjs save. Run: node --test tools/test_backlog.mjs
import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import crypto from 'node:crypto';
import vm from 'node:vm';
import { spawnSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';
const repo = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const script = path.join(repo, 'tools/backlog.mjs');
const files = ['matching-roadmap', 'tech-debt', 'port-backlog', 'research-backlog'];

// Copy the real backlogs into a temp root so save never touches the checkout.
function fixture() {
  const root = fs.mkdtempSync(path.join(os.tmpdir(), 'backlog-test-'));
  fs.mkdirSync(path.join(root, 'docs/archive'), {recursive: true});
  for (const file of files) {
    fs.copyFileSync(path.join(repo, 'docs', file+'.js'), path.join(root, 'docs', file+'.js'));
    fs.copyFileSync(path.join(repo, 'docs/archive', file+'-done.js'), path.join(root, 'docs/archive', file+'-done.js'));
  }
  return root;
}
const run = (root, args, input) => spawnSync('node', [script, ...args], {input, encoding: 'utf8', env: {...process.env, BACKLOG_ROOT: root}});
const portPath = root => path.join(root, 'docs/port-backlog.js');
const base = root => crypto.createHash('sha256').update(fs.readFileSync(portPath(root))).digest('hex');
const load = root => { const c = {window:{}}; vm.runInNewContext(fs.readFileSync(portPath(root), 'utf8'), c); return c.window.BACKLOGS.port.data; };
const save = (root, edit) => run(root, ['save'], JSON.stringify({backlog: 'port', base: base(root), ...edit}));

test('upsert edits an existing ticket and returns the new hash', () => {
  const root = fixture();
  const r = save(root, {op: 'upsert', item: {id: 'P04', title: 'Edited', status: 'In progress'}});
  assert.equal(r.status, 0, r.stderr);
  assert.equal(JSON.parse(r.stdout).hash, base(root));
  const item = load(root).activities.find(i => i.id === 'P04');
  assert.equal(item.title, 'Edited');
  assert.equal(item.status, 'In progress');
  assert.equal(run(root, ['check']).status, 0);
});

test('upsert creates a ticket with defaults after the highest order', () => {
  const root = fixture();
  const before = load(root);
  const r = save(root, {op: 'upsert', item: {id: 'P9999', title: 'New card', phase: before.phases[0].id}});
  assert.equal(r.status, 0, r.stderr);
  const data = load(root), item = data.activities.find(i => i.id === 'P9999');
  assert.equal(item.status, data.columns[0]);
  assert.equal(JSON.stringify(item.depends), '[]');
  // New tickets go after every order value used so far, archived tickets included (orders are never reused).
  const c = {window: {}};
  vm.runInNewContext(fs.readFileSync(path.join(root, 'docs/archive/port-backlog-done.js'), 'utf8'), c);
  const archived = c.window.BACKLOG_ARCHIVES.port.map(i => i.order);
  assert.equal(item.order, Math.max(...before.activities.map(i => i.order), ...archived) + 1);
});

test('reorder swaps order values among the listed tickets only', () => {
  const root = fixture();
  const sorted = [...load(root).activities].sort((a, b) => a.order - b.order);
  const [a, b, c] = sorted;
  const r = save(root, {op: 'reorder', ids: [b.id, a.id]});
  assert.equal(r.status, 0, r.stderr);
  const after = new Map(load(root).activities.map(i => [i.id, i.order]));
  assert.equal(after.get(b.id), a.order);
  assert.equal(after.get(a.id), b.order);
  assert.equal(after.get(c.id), c.order);
});

test('stale base hash is rejected without writing', () => {
  const root = fixture();
  const original = fs.readFileSync(portPath(root), 'utf8');
  const r = run(root, ['save'], JSON.stringify({backlog: 'port', base: 'old', op: 'upsert', item: {id: 'P04', title: 'x'}}));
  assert.equal(r.status, 3);
  assert.equal(JSON.parse(r.stderr).code, 'stale');
  assert.equal(fs.readFileSync(portPath(root), 'utf8'), original);
});

test('invalid edits are rejected without writing', () => {
  const root = fixture();
  const original = fs.readFileSync(portPath(root), 'utf8');
  const other = load(root).activities[1].id;
  for (const edit of [
    {op: 'upsert', item: {id: 'P04', depends: ['NOPE-1']}},
    {op: 'upsert', item: {id: 'P04', status: 'Nonsense'}},
    {op: 'upsert', item: {id: 'P04', phase: 'Q99'}},
    {op: 'upsert', item: {id: 'TD-001', title: 'Duplicate of a tech-debt ID'}},
    {op: 'upsert', item: {id: 'P9998'}},
    {op: 'reorder', ids: ['P04', 'NOPE']},
    {op: 'reorder', ids: [other, other]},
    {op: 'explode'},
  ]) {
    const r = save(root, edit);
    assert.equal(r.status, 2, JSON.stringify(edit));
    assert.equal(JSON.parse(r.stderr).code, 'invalid');
  }
  assert.equal(run(root, ['save'], 'not json').status, 2);
  assert.equal(fs.readFileSync(portPath(root), 'utf8'), original);
});

test('moving to Done then sync archives the ticket and check passes', () => {
  const root = fixture();
  const r = save(root, {op: 'upsert', item: {id: 'P04', status: 'Done'}});
  assert.equal(r.status, 0, r.stderr);
  assert.notEqual(run(root, ['check']).status, 0);
  assert.equal(run(root, ['sync']).status, 0);
  assert.equal(run(root, ['check']).status, 0);
  assert.ok(load(root).completed_ids.includes('P04'));
});

test('schema: unknown fields are rejected and new tickets get every required field', () => {
  const root = fixture();
  assert.equal(save(root, {op: 'upsert', item: {id: 'P04', severity: 'Warning'}}).status, 2);
  assert.equal(save(root, {op: 'upsert', item: {id: 'P04', read: 'not a list'}}).status, 2);
  assert.equal(save(root, {op: 'upsert', item: {id: 'P9997', title: 'Fresh'}}).status, 0);
  const item = load(root).activities.find(i => i.id === 'P9997');
  assert.deepEqual(Object.keys(item), ['id', 'order', 'phase', 'size', 'status', 'depends', 'row', 'read', 'title', 'description', 'done_when']);
});

test('schema: check rejects drifted columns, sizes or fields', () => {
  for (const [from, to] of [['"Blocked"', '"Parked"'], ['"XL": "split it first"', '"XXL": "split it first"'], ['"done_when":', '"done_by":']]) {
    const root = fixture();
    fs.writeFileSync(portPath(root), fs.readFileSync(portPath(root), 'utf8').replace(from, to));
    assert.notEqual(run(root, ['check']).status, 0, from);
  }
});
