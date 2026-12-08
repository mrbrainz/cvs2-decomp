#!/usr/bin/env python3
"""Tests for the dashboard page's PCSX2 runtime view (R164). Backend: dashboard-tauri/core/tests/runtime.rs.

  python3 tools/test_match_runtime.py
"""
import shutil
import subprocess
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

PAGE = r"""
const assert=require('assert'),els={},calls=[],timers=[];
const el=id=>els[id]||(els[id]={id,hidden:['rt','rtslot','wbrt'].includes(id),value:'',checked:false,textContent:'',innerHTML:'',append(){},prepend(){},focus(){},isConnected:true,querySelector(){return null},showModal(){this.open=true}});
globalThis.document={getElementById:el,activeElement:null,hidden:false,addEventListener(){}};
globalThis.setTimeout=f=>timers.push(f);globalThis.clearTimeout=()=>{timers.length=0};
let token='OLD',paused=false,pc='0x00101000',cycles=1,life='100',clean=true,gone=false;const points={breakpoints:[],watchpoints:[]};
const status=()=>gone?{connected:false,port:21512}:{connected:true,alive:true,paused,stop:paused?{pc,function:pc==='0x00102000'?'hitter':'main_loop',cycles}:null,note:null};
const state=()=>({clean,whole:true,warning:clean?null:'patched <b>'});
globalThis.fetch=async(u,o)=>{if(u==='/api/pipeline/status')return{ok:true,status:200,json:async()=>({token})};
 assert.equal(u,'/api/runtime');const b=JSON.parse(o.body);if(b.token!=='T'){token='T';return{ok:false,status:403,json:async()=>({error:'token'})};}
 calls.push(b);let v=status();const a=b.action;
 if(a==='snapshot'){assert.ok(paused,'the page asked for a running game');v={pc,function:status().stop.function,entry:pc==='0x00102000',gpr:[['a0','0000000000481780']],args:[{reg:'a0',value:'0x00481780',type:'PLW *wk',used:true,player:1,values:[life,'0']},{reg:'a1',value:'0x1',used:false}],frames:[{function:'hitter'}],players:['0x00481780','0x00481D50'],code:state(),points,
   fields:[{off:0x144,typ:'s16',name:'vital',note:'<i>',p:[life,'7']},{off:0x21C,typ:'HITPOS',name:'hit_pos[3]',note:'',p:['struct','struct']}]};}
 else if(a==='check')v=state();
 else if(a==='break'){points.breakpoints=[{address:'0x00102000',function:'hitter',enabled:true}];if(b.resume)paused=false;v={address:'0x00102000',points};}
 else if(a==='unbreak'||a==='watch')v={points};
 else if(a==='save')v={note:'Asked PCSX2 to save'};
 else if(a!=='status'){paused=a!=='resume';cycles++;v=status();}
 return{ok:true,status:200,json:async()=>v}};
const settle=async()=>{for(let i=0;i<80;i++)await new Promise(r=>setImmediate(r));},tick=async()=>{const t=timers.splice(0);for(const f of t)f();await settle();},last=a=>calls.filter(c=>c.action===a).at(-1);
"""
DRIVE = r"""
(async()=>{const $=el;await settle();assert.equal($('rtslot').hidden,false);assert.equal($('rtopen').textContent,'PCSX2: running');assert.ok($('rtstep').disabled);
 $('rtopen').onclick();await settle();assert.ok(!last('snapshot'),'nothing is read while running');
 $('rtpause').onclick();await settle();assert.equal($('rtopen').textContent,'PCSX2: paused at main_loop');assert.ok($('rtlist').innerHTML.includes('vital')&&!$('rtstep').disabled);
 const n=calls.filter(c=>c.action==='snapshot').length;await tick();assert.equal(calls.filter(c=>c.action==='snapshot').length,n,'one read per stop');
 life='90';$('rtstep').onclick();await settle();$('rtchanged').checked=true;$('rtchanged').onchange();assert.ok($('rtlist').innerHTML.includes('class="bad"><code>90')&&!$('rtlist').innerHTML.includes('hit_pos'));
 $('rtlist').onclick({target:{closest:()=>({dataset:{i:'0'}})}});assert.ok($('rtpick').innerHTML.includes('&lt;i&gt;'));assert.match($('rtpick').innerHTML,/traced \(PCSX2, \d{4}-\d\d-\d\d\): stopped at `main_loop` 0x00101000; PLW\+0x144 `vital` P1 \(0x00481780\) = 90, P2 \(0x00481D50\) = 7\./);
 $('rtpick').onclick({target:{dataset:{watch:'2'}}});await settle();assert.deepEqual(last('watch'),{token:'T',action:'watch',address:'0x00481E94',length:2,type:'write'});
 $('rtstate').value='3';$('rtsave').onclick();assert.ok($('rtconfirm').open&&!last('save'));$('rtconfirm').onclose();assert.ok(!last('save'),'cancel saves nothing');$('rtconfirm').returnValue='ok';$('rtconfirm').onclose();await settle();assert.deepEqual(last('save'),{token:'T',action:'save',slot:3,confirm:true});assert.ok($('rtstatus').textContent.endsWith('Asked PCSX2 to save'));
 $('rt').onkeydown({key:'Escape',preventDefault(){},stopPropagation(){}});assert.equal($('rt').hidden,true);
 $('wbtarget').value='dm/hitter';$('wbbreak').onclick();await settle();assert.deepEqual(last('break'),{token:'T',action:'break',target:'dm/hitter',resume:true});assert.equal($('wbrttext').textContent,'Waiting for the game to call hitter…');
 paused=true;pc='0x00102000';cycles++;clean=false;await tick();assert.equal($('wbrttext').textContent,'hitter called: a0 PLW *wk = 0x00481780 (P1) [vital 90] — patched <b>');
 $('rtopen').onclick();await settle();assert.equal($('rtwarn').textContent,'patched <b>');assert.ok($('rtpick').innerHTML.includes('No citation'),'a patched game is not cited');
 $('rtpoints').onclick({target:{dataset:{unbreak:'0x00102000'}}});await settle();assert.equal($('wbrt').hidden,true);assert.equal(last('unbreak').address,'0x00102000');
 gone=true;await tick();assert.equal($('rtopen').textContent,'PCSX2: not running');assert.ok($('rtmoves').hidden);
})().catch(e=>{console.error(String(e.stack).slice(0,900));process.exit(1)});
"""


class Page(unittest.TestCase):
    @unittest.skipUnless(shutil.which('node'), 'node required')
    def test_stop_step_watch_cite_and_break_on_entry(self):
        page = (ROOT / 'docs/matching-dashboard.html').read_text()
        script = page.split('// PCSX2 runtime:', 1)[1].split('\n', 1)[1].split('</script>', 1)[0]
        r = subprocess.run(['node', '-e', PAGE + script + DRIVE], capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stderr[-900:])


if __name__ == '__main__':
    unittest.main()
