#!/usr/bin/env python3
"""R165: PLW access analysis, edit and rename plans, the rollback transaction and the page. Everything runs on synthetic
instructions and throwaway git repositories with their own queue; no game data, no compiler, never this checkout's files."""
import contextlib
import json
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import match_structs as ms

A0, V0, V1, S0, RA = 4, 2, 3, 16, 31
mem = lambda op, rt, off, rs: op << 26 | rs << 21 | rt << 16 | off & 0xFFFF
LH, SB, LWC1, LW = (lambda rt, off, rs, op=op: mem(op, rt, off, rs) for op in (0x21, 0x28, 0x31, 0x23))
move = lambda rd, rs: 0x1C << 26 | rs << 21 | rd << 11 | 0x18 << 6 | 0x28  # paddub rd,rs,zero
beq = lambda rs, rt, rel: mem(4, rt, rel, rs)
JAL, JR, NOP = 3 << 26, RA << 21 | 8, 0


class Accesses(unittest.TestCase):
    def see(self, *ws):
        return ms.accesses(ws, 1 << A0)

    def test_saved_copy_survives_a_call_and_the_argument_does_not(self):
        self.assertEqual(self.see(move(S0, A0), JAL, SB(V0, 4, A0), LH(V0, 0x1C, S0), LH(V0, 0x20, A0), JR, SB(V0, 7, S0)),
                         [('sb', 4), ('lh', 0x1C), ('sb', 7)])

    def test_overwritten_register(self):
        self.assertEqual(self.see(LW(A0, 0x18, A0), LH(V0, 2, A0), JR, NOP), [('lw', 0x18)])

    def test_register_counts_only_when_every_path_holds_the_pointer(self):
        # if (v0 == 0) v1 = a0;  then v1 is read on both paths, a0 too
        self.assertEqual(self.see(beq(V0, 0, 3), NOP, beq(0, 0, 2), move(V1, A0), NOP, LH(V0, 1, V1), LH(V0, 2, A0), JR, NOP), [('lh', 2)])

    def test_list_walk_ends_the_pointer(self):  # the second pass holds the next object, not the argument
        self.assertEqual(self.see(LWC1(0, 0x30, A0), beq(V0, 0, -2), LW(A0, 0x14, A0), JR, NOP), [])

    def test_verdicts(self):
        rows = [dict(off=0, typ='s16', n=2), dict(off=4, typ='f32', n=1), dict(off=4, typ='s32', n=1), dict(off=8, typ='u8', n=1), dict(off=12, typ='s32', n=1)]
        for op, off, want in (('lh', 2, ''), ('lhu', 0, 'sign'), ('sh', 2, ''), ('lw', 0, 'width'), ('lb', 1, 'width'), ('lwc1', 4, ''), ('sw', 4, ''),
                              ('lwc1', 12, 'float'), ('lbu', 8, ''), ('lb', 9, 'unnamed'), ('lq', 0, ''), ('lwl', 1, '')):
            self.assertEqual(ms.verdict(op, off, rows), want, (op, off))


HEADER = '''typedef struct PLW {
    /* @fields PLW size=0x10 */
    /* @end PLW */
} PLW;
/* @checks PLW */
/* @endchecks PLW */
'''
SRC = 'extern char *name;\nvoid spawn(PLW *wk) {\n    wk->timer = 1; /* spawn */\n    name = "spawn";\n}\nvoid other(PLW *wk) {\n    wk->timer = 2;\n    spawn(wk);\n}\n'


@contextlib.contextmanager
def checkout():
    """A git repository with its own queue, where the build passes unless src/ or plw.h contains BREAK."""
    with tempfile.TemporaryDirectory() as d:
        root = Path(d).resolve()
        for p, text in {'include/plw.h': HEADER, 'include/fields/PLW.txt': '# list\n0x000 s8 id                     # a\n0x004 s16 timer                 # b\n',
                        'src/alpha.c': SRC, 'config/symbol_addrs.txt': 'spawn = 0x00100000; // type:func size:0x10\ntwice = 0x00100010;\ntwice_00100020 = 0x00100020;\nshimmed = 0x00100030;\n',
                        'config/c_data.txt': '', 'config/guest_pointers.txt': '# GENERATED\nsize 4\ncall other 10\ncall spawn 14 18\ncall tail 1C\ndata a 20\n', 'port/shim.c': 'void shimmed(void) {}\n', 'docs/a.md': 'spawn\n',
                        'CONTEXT.md': ''.join(f'| Match | {a} | f | – | free |\n' for a in ('Matching / automatch', 'Shared headers', 'Frame data', 'Game slice / build'))}.items():
            (root / p).parent.mkdir(parents=True, exist_ok=True)
            (root / p).write_text(text)
        subprocess.run([sys.executable, str(ROOT / 'tools/gen_struct.py'), 'include/plw.h'], cwd=root, check=True)
        git = lambda *a: subprocess.run(['git', '-c', 'user.name=t', '-c', 'user.email=t@t', *a], cwd=root, check=True, capture_output=True, text=True).stdout.strip()
        for a in (['init', '-q'], ['config', 'user.name', 't'], ['config', 'user.email', 't@t'], ['add', '.'], ['commit', '-qm', 'x']):
            git(*a)
        import matching
        builds = []

        def run(args, r, log):
            if args[0] == 'git':
                return real(args, r, log)
            builds.append(Path(args[-1]).name if args[0] != 'ninja' else 'ninja')
            if args[0] == 'ninja' and any('BREAK' in (root / p).read_text() for p in ('src/alpha.c', 'include/plw.h')):
                raise ValueError('ninja failed')
        real = ms.run
        with mock.patch.object(matching, 'default_queue', lambda: root / 'try/matching'), mock.patch.object(matching, 'ensure_inputs'), \
                mock.patch.object(ms, 'run', run), mock.patch.object(ms, 'export', lambda *a: dict(characters=[])):
            yield root, git, builds


def go(kind, root, owner=None, **req):
    with tempfile.TemporaryFile('w') as log:
        return ms.transact(kind, req, owner, root, log)


TIMER = '0x004 s16 timer                 # b'


class Transaction(unittest.TestCase):
    def clean(self, root, git):
        self.assertEqual(git('status', '--porcelain', '--', 'src', 'include', 'config'), '')
        self.assertFalse((root / 'try/matching/struct-edit.json').exists())

    def test_field_rename_rewrites_uses_header_and_commits(self):
        with checkout() as (root, git, _):
            r = go('edit', root, old=TIMER, new=dict(off='0x004', typ='s16', fld='count', cmt='seen'))
            self.assertEqual(r['changed'], ['include/fields/PLW.txt', 'include/plw.h', 'src/alpha.c'])
            self.assertEqual((root / 'src/alpha.c').read_text().count('wk->count'), 2)
            self.assertIn('s16 count; /* seen */', (root / 'include/plw.h').read_text())
            self.assertIn('PLW timer -> count', git('log', '-1', '--format=%s'))
            self.clean(root, git)

    def test_symbol_rename_leaves_strings_and_prose(self):
        with checkout() as (root, git, builds):
            go('rename', root, old='spawn', new='aaa')
            text = (root / 'src/alpha.c').read_text()
            self.assertIn('void aaa(PLW *wk)', text)
            self.assertIn('name = "spawn"', text)
            self.assertIn('aaa = 0x00100000;', (root / 'config/symbol_addrs.txt').read_text())
            self.assertEqual((root / 'docs/a.md').read_text(), 'spawn\n')
            self.assertEqual((root / 'config/guest_pointers.txt').read_text(), '# GENERATED\nsize 4\ncall aaa 14 18\ncall other 10\ncall tail 1C\ndata a 20\n')
            self.assertEqual((builds[:2], builds[-1]), (['--split', 'ninja'], 'check'))
            self.clean(root, git)

    def test_failed_build_puts_everything_back_and_rebuilds(self):
        with checkout() as (root, git, builds):
            for kind, req in (('edit', dict(old=TIMER, new=dict(off='0x004', typ='s16', fld='BREAK', cmt='x'))), ('rename', dict(old='spawn', new='BREAK'))):
                head = git('rev-parse', 'HEAD')
                with self.assertRaisesRegex(ValueError, 'ninja failed; every file was put back'):
                    go(kind, root, **req)
                self.assertEqual((head, builds[-1]), (git('rev-parse', 'HEAD'), 'ninja'))
                self.clean(root, git)

    def test_label_change_and_interrupt_are_undone(self):
        with checkout() as (root, git, _):
            exports = iter([dict(characters=[1]), dict(characters=[2])])
            with mock.patch.object(ms, 'export', lambda *a: next(exports)), self.assertRaisesRegex(ValueError, 'frame-data labels'):
                go('rename', root, old='spawn', new='start')
            self.clean(root, git)
            with mock.patch.object(ms, 'gates', side_effect=KeyboardInterrupt), self.assertRaises(KeyboardInterrupt):
                go('edit', root, old=TIMER, new=dict(off='0x004', typ='s16', fld='count', cmt='x'))
            self.clean(root, git)

    def test_killed_edit_is_undone_by_the_next_one_but_later_work_is_kept(self):
        with checkout() as (root, git, _):
            old = (root / 'src/alpha.c').read_text()
            journal = root / 'try/matching/struct-edit.json'
            journal.parent.mkdir(parents=True)
            journal.write_text(json.dumps(dict(files={'src/alpha.c': [old, 'half done\n']}, split=False)))
            (root / 'src/alpha.c').write_text('someone else\n')
            with self.assertRaisesRegex(ValueError, 'changed after an interrupted edit'):
                go('edit', root, old=None, new=None)
            self.assertEqual((root / 'src/alpha.c').read_text(), 'someone else\n')
            (root / 'src/alpha.c').write_text('half done\n')
            self.assertEqual(go('edit', root, old=None, new=None)['message'], 'Nothing to change.')
            self.assertEqual((root / 'src/alpha.c').read_text(), old)
            self.clean(root, git)

    def test_held_row_refuses(self):
        with checkout() as (root, git, _):
            c = root / 'CONTEXT.md'
            c.write_text(c.read_text().replace('| Shared headers | f | – | free |', '| Shared headers | f | them | claimed |'))
            with self.assertRaisesRegex(ValueError, 'Shared headers is held by them'):
                go('edit', root, old=None, new=None)
            go('edit', root, 'them', old=None, new=None)

    def test_refused_requests_change_nothing(self):
        field = dict(off='0x008', typ='s16', fld='x', cmt='seen')
        bad = [dict(new=dict(field, **x)) for x in (dict(off='8'), dict(off='0x8; rm'), dict(typ='long'), dict(typ='s16; int y'), dict(fld='a b'), dict(fld='int'),
                                                    dict(fld='x[2'), dict(fld='timer'), dict(cmt=''), dict(cmt='a */ int x; /*'), dict(cmt='a\nb'), dict(off='0x005'))]
        bad += [dict(old='0x004 s16 gone # b'), dict(tu='../../etc/passwd'), dict(tu='gone'), dict(tu='--dry')]
        with checkout() as (root, git, builds):
            for req in bad:
                with self.subTest(req), self.assertRaises(ValueError):
                    go('edit', root, **dict(dict(old=None, new=None), **req))
            for old, new in (('spawn', 'other'), ('spawn', 'a b'), ('spawn', 'int'), ('spawn', '../x'), ('spawn', '$(id)'), ('twice', 'x1'), ('gone', 'x1'),
                             ('shimmed', 'x1'), ('spawn', 'spawn'), ('.*', 'x1'), (None, 'x1'), ('spawn', '-x')):
                with self.subTest(old=old, new=new), self.assertRaises(ValueError):
                    go('rename', root, old=old, new=new)
            self.assertEqual(builds, [])
            self.clean(root, git)


PAGE = r"""
const assert=require('assert'),els={},calls=[];let running=0,result=null;
const el=id=>els[id]||(els[id]={id,hidden:id==='st',value:'',checked:false,textContent:'',innerHTML:'',attrs:{},setAttribute(k,v){this.attrs[k]=v},focus(){},isConnected:true,querySelector(){return null},querySelectorAll(){return[]}});
globalThis.document={getElementById:el,activeElement:null};const st=globalThis.setTimeout;globalThis.setTimeout=f=>st(f,0);
const row={off:4,size:2,inner:false,typ:'s16',fld:'timer',cmt:'<b>',line:'RAW',uses:{lh:3},conflicts:[{kind:'sign',op:'lhu',off:4,count:1,functions:['a/b']}]};
globalThis.fetch=async(u,o)=>{let v,ok=true;if(u==='/api/pipeline/status')v={token:'T',integrating:running-->0,integration_result:result};
 else{const b=JSON.parse(o.body);assert.equal(u,'/api/structs');assert.equal(b.token,'T');calls.push(b);
  v=b.action==='map'?{rows:[{...row,off:0,fld:'id',conflicts:[],uses:{}},row],unnamed:[],functions:9,pending:false}:b.action==='symbols'?{symbols:[{name:'spawn',address:0x100000,size:16,kind:'function',tu:'alpha'}],total:1}:(running=3,{started:true});}
 return{ok,status:200,json:async()=>v}};
const settle=async()=>{for(let i=0;i<60;i++)await new Promise(r=>setImmediate(r));await new Promise(r=>st(r,40));},ev=i=>({target:{closest:()=>({dataset:{i}})},preventDefault(){}});
"""
DRIVE = r"""
(async()=>{const $=el;$('stopen').onclick();await settle();assert.ok($('stlist').innerHTML.includes('0x004')&&$('stlist').innerHTML.includes('lh 3'));assert.ok($('ststatus').textContent.includes('1 with conflicts'));
 $('stonly').checked=true;$('stonly').onchange();assert.ok(!$('stlist').innerHTML.includes('>id<'));
 $('stlist').onclick(ev('1'));assert.ok($('stdetail').innerHTML.includes('a/b'));assert.ok($('stform').innerHTML.includes('&lt;b&gt;'));
 $('stoff').value='0x004';$('sttyp').value='u16';$('stfld').value='timer';$('stcmt').value='c';$('sttu').value='';result={error:'ninja failed; every file was put back.'};
 $('stform').onsubmit({preventDefault(){}});await settle();assert.deepEqual(calls.at(-1),{token:'T',action:'edit',old:'RAW',new:{off:'0x004',typ:'u16',fld:'timer',cmt:'c'},tu:''});
 assert.equal($('sterr').textContent,'ninja failed; every file was put back.');assert.equal($('ststatus').textContent,'Not changed');
 $('sttab-sym').onclick();await settle();$('stlist').onclick(ev('0'));$('stnew').value='start';result={changed:[],commit:'abcdef012345',message:'rename spawn -> start'};
 $('stform').onsubmit({preventDefault(){}});await settle();assert.ok(calls.some(c=>c.action==='rename'&&c.old==='spawn'&&c.new==='start'));
 assert.equal($('ststatus').textContent,'Byte-identical and committed: rename spawn -> start · abcdef012');
 $('st').onkeydown({key:'Escape',preventDefault(){},stopPropagation(){}});assert.equal($('st').hidden,true);
})().catch(e=>{console.error(String(e.message).slice(0,400));process.exit(1)});
"""


class Page(unittest.TestCase):
    @unittest.skipUnless(shutil.which('node'), 'node required')
    def test_edit_and_rename(self):
        page = (ROOT / 'docs/matching-dashboard.html').read_text()
        script = page.split('// Structs and symbols:', 1)[1].split('\n', 1)[1].split('</script>', 1)[0]
        r = subprocess.run(['node', '-e', PAGE + script + DRIVE], capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stderr[-600:])


if __name__ == '__main__':
    unittest.main()
