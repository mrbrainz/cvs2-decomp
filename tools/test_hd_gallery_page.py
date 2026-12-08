#!/usr/bin/env python3
"""P138: the HD gallery page's keyboard review queues, run headless in node against a small fake DOM and a fake app
(no browser, no server, no disc data). The page script is the real one from docs/hd-gallery.html."""
import os, shutil, subprocess, unittest

PAGE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "docs", "hd-gallery.html")

HARNESS = r"""
const PER=2;                                            // cards per page in the fake app: paging must work mid-review
class El{constructor(tag="div"){this.tagName=tag.toUpperCase();this.children=[];this.style={};this.dataset={};this.hidden=false;this.disabled=false;
  this.value="";this.className="";this.l={};this.offsetParent={};this.firstChild={textContent:""};this._t="";
  this.classList={add(){},remove(){},toggle(){}};this.options=[];this.checked=false}
 get textContent(){return this._t}set textContent(v){this._t=String(v)}
 get innerHTML(){return this._h||""}set innerHTML(v){this._h=v;this.children=[];if(this.id==="more")btn=v?new El("button"):null}
 appendChild(c){this.children.push(c);c.parent=this;return c}append(...c){c.forEach(x=>this.appendChild(x))}
 replaceChildren(...c){this.children=[];this.append(...c)}insertAdjacentHTML(){}remove(){if(this.parent)this.parent.children=this.parent.children.filter(x=>x!==this)}
 addEventListener(k,f){(this.l[k]=this.l[k]||[]).push(f)}dispatchEvent(e){for(const f of this.l[e.type]||[])f(e)}
 querySelector(){return null}querySelectorAll(){return[new El(),new El()]}blur(){}focus(){}scrollIntoView(){}getBoundingClientRect(){return{left:0,width:1}}
 get lastElementChild(){return this.children[this.children.length-1]||new El()}}
let btn=null;const els={};const body=new El("body");
globalThis.Option=class extends El{constructor(t,v){super("option");this._t=t;this.value=v}};
globalThis.Image=class{set src(v){queueMicrotask(()=>this.onerror&&this.onerror())}};
const doc={l:{},hidden:false,createElement:t=>new El(t),addEventListener(k,f){(this.l[k]=this.l[k]||[]).push(f)},
 querySelector(s){if(s==="#more button")return btn;if(!/^#\w+$/.test(s))return new El();const id=s.slice(1);if(!els[id]){els[id]=new El();els[id].id=id}return els[id]},
 querySelectorAll(s){return s==="#grid .c"?this.querySelector("#grid").children.filter(c=>c._it):s===".lab"?[new El(),new El()]:[]}};
globalThis.document=doc;globalThis.localStorage={getItem:()=>null,setItem(){}};globalThis.innerWidth=800;globalThis.innerHeight=600;
globalThis.setTimeout=()=>0;                            // the panel polls are not under test
// ---- the app: candidates by key; items filtered, ordered and paged as core/src/gallery.rs does
const out=(miss,why)=>({policy:"menu-seedvr2",miss,why:[why]});
const C=(id,o)=>({id,class:"menu",recipe:"r",method:"seedvr2",worker:"w",state:"in_review",hard:[],flags:[],audit:null,outlier:null,post:"p",raw:"w",...o});
const db={a:[C(1,{outlier:out(0.1,"corr 0.94 < 0.95")})],b:[C(2,{})],c:[C(3,{outlier:out(0.2,"colour_drift 9 > 8")}),C(4,{outlier:out(2,"text: 2 words changed")})],
 d:[C(5,{outlier:out(null,"text check skipped")})],e:[C(6,{state:"approved",audit:"pending",approved_by:"policy:menu-seedvr2@1"}),C(7,{})],
 f:[C(8,{state:"approved",audit:"pending",approved_by:"policy:menu-seedvr2@1"})],g:[C(9,{outlier:out(0.5,"colour_drift 12 > 8")})],h:[C(10,{outlier:out(9,"x"),class:"char_sprite"})]};
const miss=c=>c.state==="in_review"&&c.class!=="char_sprite"&&c.outlier?(c.outlier.miss??-1):null;
const worst=k=>Math.max(-9,...db[k].map(miss).filter(x=>x!==null));
const sent=[];let restart=false;
globalThis.fetch=async(url,o)=>{const u=new URL(url,"http://x"),q=u.searchParams,p=u.pathname;let v={};
 if(p==="/api/gallery/groups")v={total:8,done:0,issues:0,groups:[],orphans:[],hd_dir:"x",classes:{}};
 else if(p==="/api/gallery/items"){let ks=Object.keys(db);const st=q.get("state"),one=q.get("key");
  if(one)ks=[one];else if(st==="outliers")ks=ks.filter(k=>worst(k)>-9).sort((x,y)=>worst(y)-worst(x));
  else if(st==="audit")ks=ks.filter(k=>db[k].some(c=>c.audit==="pending"));
  const at=+(q.get("offset")||0);
  v={count:ks.length,items:ks.slice(at,at+PER).map(k=>({key:k,orig:[8,8],done:false,hd:null,issues:[],candidates:structuredClone(db[k])})),
   coord:{ok:true,addr:"c",in_review:1,reasons:["halo","other"],recipes:[],outliers_supported:!restart}}}
 else if(p==="/api/gallery/review"){const b=JSON.parse(o.body);sent.push([b.candidate,b.decision,b.reason||null]);const c=Object.values(db).flat().find(c=>c.id===b.candidate);
  if(c.audit==="pending"){c.audit=b.decision==="approve"?"passed":"failed";v={audit:c.audit,next:null}}
  else{c.state=b.decision==="approve"?"approved":"rejected";v={state:c.state,pack:["k"],next:"lanczos-alpha"}}}
 else v={error:"off"};
 return{status:200,ok:true,json:async()=>structuredClone(v)}};
const settle=async()=>{for(let i=0;i<60;i++)await new Promise(r=>setImmediate(r))};
const key=async k=>{for(const f of doc.l.keydown)f({key:k,target:body,preventDefault(){}});await settle()};
const shown=()=>cand&&cand.id;
"""

DRIVE = r"""
(async()=>{const eq=require("assert").deepStrictEqual;await settle();$("#autonext").checked=true;
 await key("o");eq($("#state").value,"outliers");
 await key("n");eq(shown(),4,"the card furthest off opens with its worst candidate");
 if(!$("#cinfo").innerHTML.includes("text: 2 words changed"))throw Error("failing metric not shown");
 await key("r");eq(sent.length,0,"a reject needs a reason");
 await key("1");await key("r");eq(sent.pop(),[4,"reject","halo"]);
 eq(shown(),3,"the card's other outlier");await key("a");
 eq(shown(),9,"then the next card");
 await key("a");eq(sent.pop(),[9,"approve",null]);
 eq(shown(),1,"next page loaded without skipping a card");
 await key("a");eq(shown(),5,"unmeasured last");await key("a");
 eq(shown(),5);if(!$("#rmsg").textContent.includes("nothing more"))throw Error($("#rmsg").textContent);
 eq(Object.values(db).flat().filter(c=>miss(c)!==null).length,0,"queue worked through");
 eq(db.b[0].state+db.h[0].state,"in_reviewin_review","cards outside the queue untouched");
 await key("Escape");eq(cur,null);sent.length=0;
 await key("u");await key("ArrowRight");eq(shown(),6,"the audit pick, not the card's other candidate");
 await key("a");eq(shown(),8,"a card with another candidate in review does not hold up the audit queue");
 await key("2");await key("r");eq(sent,[[6,"approve",null],[8,"reject","other"]]);
 await key("Escape");restart=true;await key("o");if(!$("#info").textContent.includes("restart it"))throw Error("old coordinator not reported");
 process.stdout.write("ok");process.exit(0)})().catch(e=>{console.error(e);process.exit(1)});
"""


@unittest.skipUnless(shutil.which("node"), "node not installed")
class GalleryKeyboardQueues(unittest.TestCase):
    def test_outlier_and_audit_queues_from_the_keyboard(self):
        with open(PAGE, encoding="utf-8") as f:
            script = f.read().split("<script>", 1)[1].split("</script>", 1)[0]
        r = subprocess.run(["node", "-"], input=HARNESS + script + DRIVE, capture_output=True, text=True, timeout=60)
        self.assertEqual((r.returncode, r.stdout), (0, "ok"), r.stderr[-3000:])


if __name__ == "__main__":
    unittest.main()
