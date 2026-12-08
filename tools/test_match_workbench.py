#!/usr/bin/env python3
"""R162: Function Workbench backend and page. The compile tests use a matched function and the local toolchain and are
skipped without them; promotion is checked against stand-ins here, never against this checkout's queue."""
import json
import os
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import match_workbench as wb

TOOLS = all((ROOT / p).exists() for p in ('disc/SLUS_202.46', '.venv/bin/python', 'tools/mwccgap/mwccgap.py', 'tools/bin',
                                          'tools/compilers/mwcps2-2.4-001213')) and shutil.which('mipsel-linux-gnu-objdump')
MATCHED = 'pl0c_17D6B0/pl0c_eff_set'


class Source(unittest.TestCase):
    def test_definition_span(self):
        src = ('#include "a.h"\nint f(int);\n/* f() { */\nint g(void) {\n    return f(1);\n}\n#pragma x\nstatic int f(int a) {\n'
               '    if (a) { return "}"[0]; }\n    return 0;\n}\nint old(a, b)\n    int a;\n    char *b;\n{\n    return a;\n}\n'
               'int call(void);\nint t = f(2);\n')
        a, _, b = wb.definition_span(src, 'f')
        self.assertTrue(src[a:b].startswith('static int f(int a) {') and src[a:b].endswith('return 0;\n}'), src[a:b])
        a, brace, b = wb.definition_span(src, 'old')
        self.assertEqual((src[a:a + 12], src[brace], src[b - 1]), ('int old(a, b', '{', '}'))
        self.assertIsNone(wb.definition_span(src, 'call'))
        self.assertIsNone(wb.definition_span('int p(void);\nint q(void) {\n}\n', 'p'))

    def test_rows_align_and_flag_what_the_score_ignores(self):
        t = ['lui v0,%hi(D_A)', 'lui v1,0x3f80', 'jal one', 'addiu a0,zero,1', 'jr ra']
        c = ['lui v0,%hi(D_B)', 'lui v1,0x4000', 'jal one', 'jr ra', 'nop']
        rows = wb.diff_rows(['lui v0', 'lui v1', 'jal ', 'addiu a0,zero,1', 'jr ra'], ['lui v0', 'lui v1', 'jal ', 'jr ra', 'nop '], t, c)
        self.assertEqual([r[0] for r in rows], ['symbol', 'constant', '', '-', ''])
        self.assertEqual(rows[3], ['-', 'addiu a0,zero,1', None])

    def test_one_spelling_for_both_columns(self):
        splat = wb.splat_rows('glabel f\n    /* 10 00100010 00000000 */  lw $v0, %lo(D_1 + 0x10)($a0)\n'
                              '    /* 14 00100014 00000000 */  bnez $v0, .L00100020\n    /* 18 00100018 00000000 */  addiu $sp, $sp, -0x20\n')
        obj = wb.objdump_rows('   0:\tlw\tv0,16(a0)\n\t\t\t0: R_MIPS_LO16\tD_1\n   4:\tbne\tv0,zero,10 <f+0x10>\n   8:\taddiu\tsp,sp,-32\n')
        self.assertEqual(splat, ['lw v0,%lo(D_1+0x10)(a0)', 'bnez v0,+0x10', 'addiu sp,sp,-0x20'])
        self.assertEqual([wb.show(r) for r in obj], splat)

    def test_bad_targets_are_refused(self):
        for bad in ('', 'a', '../x/y', 'a/b;c', None, 'a/b/c'):
            with self.assertRaises(ValueError):
                wb.split(bad)


class Drafts(unittest.TestCase):
    """Draft text cannot make the compiler, mwccgap or the assembler read another file."""
    def test_refused(self):
        for bad in ('#include "/etc/passwd"', '#include "../../x.h"', '#include <stdio.h>', '# include "a.txt"', '#/**/include "/a.h"',
                    '#inc\\\nlude "/a.h"', '??=include "/a.h"', '%:include "/a.h"', '#include "Z:\\\\x.h"', '#define H "/a.h"\n#include H',
                    '#include_next "/a.h"', 'char *s = "/*";\n#include "/a.h"\nchar *e = "*/";', 'int x;\r#include "/a.h"',
                    'INCLUDE_ASM("../../../etc", passwd);', 'INCLUDE_RODATA("asm", x);', 'asm(".incbin \\"/etc/passwd\\"");', '  .include "x"', 'a\0b'):
            with self.subTest(bad), self.assertRaises(ValueError):
                wb.check_draft(bad)
            with self.subTest(bad), mock.patch.object(wb.subprocess, 'run', side_effect=AssertionError('started a process')), self.assertRaises(ValueError):
                wb.compile_diff(dict(target='alpha/one', text=bad))

    def test_accepted(self):
        wb.check_draft('#include "common.h"\n#include "m2c.h" /* macros */\n#define A 1\nvoid f(S *p) { p->include = s.inc; }\n')

    def test_background_actions_check_too(self):
        with tempfile.TemporaryDirectory() as d:
            f = Path(d) / 'x.c'
            f.write_text('#include "/etc/passwd"\n')
            a = SimpleNamespace(target='alpha/one', draft=str(f), work=d + '/w', time=1, j=1, row_owner=None)
            for op in (wb.permute, wb.promote):
                with mock.patch.object(wb.subprocess, 'Popen', side_effect=AssertionError('started a process')), self.assertRaisesRegex(ValueError, 'project headers'):
                    op(a)


class Promote(unittest.TestCase):
    """The draft only ever goes to match_queue_integrate, and only its own target is integrated."""
    def promote(self, staged, target='alpha/one', src='INCLUDE_ASM("asm/nonmatchings/alpha", one);\n'):
        import match_queue_integrate as mqi
        with tempfile.TemporaryDirectory() as d:
            root, draft = Path(d), Path(d) / 'd.c'
            draft.write_text('void one(void) {\n}\n')
            (root / 'src').mkdir()
            (root / 'src/alpha.c').write_text(src)
            with mock.patch.object(mqi, 'stage_targets', return_value=dict(dict(staged=[], near_misses=[], compile_failures=[], gate_rejected=[]), **staged)) as stage, \
                    mock.patch.object(mqi, 'integrate_queue', return_value=dict(integrated=[target], commit='c', failed={})) as go:
                out = wb.promote(SimpleNamespace(target=target, draft=str(draft), row_owner='me'), root)
            self.draft = str(draft)
            return out, stage, go

    def test_only_this_target(self):
        out, stage, go = self.promote(dict(staged=['alpha/one']))
        self.assertEqual(out['integrated'], ['alpha/one'])
        self.assertEqual(stage.call_args.args, (['alpha/one=' + self.draft],))
        self.assertNotIn('flush', stage.call_args.kwargs)
        go.assert_called_once_with(['alpha/one'], row_owner='me')

    def test_unproven_draft_stops_before_integration(self):
        out, _, go = self.promote(dict(near_misses=[dict(target='alpha/one', diff=3)]))
        self.assertEqual(out['failed'], {'alpha/one': 'not staged: 3 diff lines left'})
        go.assert_not_called()

    def test_already_c(self):
        with self.assertRaisesRegex(ValueError, 'already C'):
            self.promote({}, src='void one(void) {\n}\n')


@unittest.skipUnless(TOOLS, 'disc, compiler or objdump missing')
class Compile(unittest.TestCase):
    def test_matched_function(self):
        d = wb.load(dict(target=MATCHED))
        self.assertEqual((d['origin'], d['promotable'], d['permutable']), ('committed', False, False))
        text = d['drafts'][0]['text']
        r = wb.compile_diff(dict(target=MATCHED, text=text))
        self.assertEqual((r['result'], r['diff'], r['hidden']), ('MATCH', 0, 0))
        self.assertEqual([x[1] for x in r['rows']], d['asm'])
        self.assertIn('0x8E) = 1;', text)
        r = wb.compile_diff(dict(target=MATCHED, text=text.replace('0x8E) = 1;', '0x8E) = 2;')))
        self.assertEqual(r['result'], 'diff')
        self.assertTrue(r['diff'] > 0 and any(x[0] == '~' for x in r['rows']))
        r = wb.compile_diff(dict(target=MATCHED, text=text.replace('0x8E) = 1;', '0x8E) = nope;')))
        self.assertEqual(r['result'], 'compile')
        self.assertIn("undefined identifier 'nope'", r['message'])
        self.assertNotIn('workbench-', r['message'])

    def test_committed_code_that_is_not_the_original_is_no_target(self):
        tu, fn = MATCHED.split('/')
        source = wb.head_source(tu).replace('0x8E) = 1;', '0x8E) = 2;')
        with self.assertRaisesRegex(ValueError, 'does not reproduce'):
            wb.committed_target(tu, fn, source)

    def test_references(self):
        r = wb.refs(dict(target=MATCHED))
        sig = next(c for c in r['callees'] if c['name'] == 'Pull_work')['signature']
        self.assertRegex(sig, r'\bPull_work\(.*\);$')
        self.assertTrue(all(t['target'] != MATCHED and t['text'].endswith('}') for t in r['twins']))


PAGE = r"""
const assert=require('assert'),els={};let calls=[],integrating=false,done=null,permuting=0;
const el=id=>els[id]||(els[id]={id,hidden:id==='wb',value:'',textContent:'',innerHTML:'',disabled:false,attrs:{},setAttribute(k,v){this.attrs[k]=v},focus(){document.activeElement=this},isConnected:true,setRangeText(t){this.value+=t}});
globalThis.document={getElementById:el,activeElement:null};globalThis.selected='alpha/one';
const st=globalThis.setTimeout;globalThis.setTimeout=f=>st(f,0);
const D={target:'alpha/one',origin:'splat',promotable:true,permutable:true,why:'',asm:['jr ra'],drafts:[{label:'Best draft, diff 2',text:'near'},{label:'Empty',text:'x'}]};
globalThis.fetch=async(u,o)=>{let ok=true,v={};if(u==='/api/pipeline/status'){v={token:'T',integrating,integration_result:done};if(integrating){integrating=false;done={integrated:['alpha/one'],commit:'abcdef0123',failed:{}};}}
 else{const b=JSON.parse(o.body);assert.equal(b.token,'T');calls.push([b.action,b.text]);
  if(b.action==='load'){if(b.target==='alpha/gone'){ok=false;v={error:'src/alpha.c has no function gone.'};}else v=structuredClone(done?{...D,origin:'committed',promotable:false,permutable:false,why:'Already matched in src/.'}:D);}
  else if(b.action==='compile')v=b.text==='good'?{result:'MATCH',diff:0,hidden:0,ms:5,rows:[['','jr ra','jr ra']]}:b.text==='bad'?{result:'compile',message:'undefined <x>',ms:4}:{result:'diff',diff:2,hidden:1,ms:6,rows:[['~','jr ra','jr <v0>'],['symbol','jal a','jal b']]};
  else if(b.action==='refs')v={twins:[{target:'beta/two',kind:'exact twin',text:'void two(void) {}'}],callees:[{name:'c',tu:'beta',signature:'int c(int a);'}]};
  else if(b.action==='permute')permuting=2;else if(b.action==='permute-result'){permuting--;v=permuting>0?{running:true}:{running:false,result:{score:0,text:'good'}};}
  else if(b.action==='promote')integrating=true;}
 return{ok,status:ok?200:400,json:async()=>v}};
const settle=async()=>{for(let i=0;i<80;i++)await new Promise(r=>setImmediate(r));await new Promise(r=>st(r,30));};
const $=el,key=async(k,x={})=>{$('wb').onkeydown({key:k,target:$('wbcode'),preventDefault(){},stopPropagation(){},...x});await settle();};
"""
DRIVE = r"""
(async()=>{
 $('openide').onclick();await settle();assert.equal($('wb').hidden,false);assert.equal($('wbcode').value,'near');assert.ok($('wbasm').innerHTML.includes('jr ra'));
 assert.equal($('wbpromote').disabled,true,'no promote before a match');
 await key('Enter');assert.ok(!calls.some(c=>c[0]==='compile'),'plain Enter is a line break');
 await key('Enter',{metaKey:true});assert.deepEqual(calls.at(-1),['compile','near']);
 assert.ok($('wbstatus').textContent.startsWith('2 diff lines · 1 symbol or constant differences'));
 assert.ok($('wbasm').innerHTML.includes('jr &lt;v0&gt;')&&$('wbasm').innerHTML.includes('class="soft"'));assert.equal($('wbpromote').disabled,true);
 $('wbcode').value='bad';await key('Enter',{ctrlKey:true});assert.equal($('wberr').hidden,false);assert.equal($('wberr').textContent,'undefined <x>');
 $('wbtab-twins').onclick();await settle();assert.ok($('wbrefs').innerHTML.includes('beta/two'));$('wbtab-callees').onclick();await settle();assert.ok($('wbrefs').innerHTML.includes('int c(int a);'));
 $('wbperm').onclick();await settle();await settle();assert.equal($('wbuse').hidden,false);$('wbuse').onclick();await settle();
 assert.equal($('wbcode').value,'good');assert.ok($('wbstatus').textContent.startsWith('Match'));assert.equal($('wbpromote').disabled,false);
 $('wbcode').value='good ';$('wbcode').oninput();assert.equal($('wbpromote').disabled,true,'an edited draft must be compiled again');
 $('wbcode').value='good';$('wbcode').oninput();$('wbpromote').onclick();await settle();await settle();
 assert.deepEqual(calls.filter(c=>c[0]==='promote'),[['promote','good']]);assert.equal($('wbpromote').disabled,true);assert.ok($('wbnote').textContent.includes('Already C'));
 $('wbtarget').value='alpha/gone';$('wbgo').onsubmit({preventDefault(){}});await settle();assert.equal($('wberr').textContent,'src/alpha.c has no function gone.');assert.equal($('wbrun').disabled,true);
 await key('Escape');assert.equal($('wb').hidden,true);
})().catch(e=>{console.error(String(e.message).slice(0,400));process.exit(1)});
"""


class Page(unittest.TestCase):
    @unittest.skipUnless(shutil.which('node'), 'node required')
    def test_edit_compile_permute_promote(self):
        page = (ROOT / 'docs/matching-dashboard.html').read_text()
        script = page.split('// Function workbench:', 1)[1].split('\n', 1)[1].split('</script>', 1)[0]
        r = subprocess.run(['node', '-e', PAGE + script.replace("const $=id=>document.getElementById(id),esc", 'const esc') + DRIVE],
                           capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stderr[-600:])


if __name__ == '__main__':
    unittest.main()
