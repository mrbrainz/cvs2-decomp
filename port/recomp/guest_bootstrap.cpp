#include "guest_bootstrap.h"
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <stdexcept>
extern "C" { extern int flWidth, flHeight; extern unsigned char flPs2State[0x420]; }
namespace cvs2::recomp {
namespace {
constexpr uint32_t fms=0x45f1f0, state=0x45edd0, mgr=0x54a8e0, blocks=0x51a8e0;
uint32_t read(uint8_t *ram, uint32_t a) {
    uint32_t v; std::memcpy(&v, span(ram,a,4),4); return v;
}
void put(uint8_t *ram, uint32_t a, uint32_t v) { std::memcpy(span(ram,a,4),&v,4); }
}
uint32_t guest_alloc(uint8_t *ram, uint32_t size) {
    // fmsAllocMemory 0x1370C0..0x137118, bottom allocation.
    uint32_t align=read(ram,fms+20), bottom=read(ram,fms+12), top=read(ram,fms+16);
    if (align != 0x40 || bottom < guest_heap || top > guest_heap+0x1700000 || bottom > top)
        throw std::runtime_error("guest FMS not initialized or corrupt");
    uint64_t n=(uint64_t(size)+align-1)&~uint64_t(align-1);
    if (n > top-bottom) return 0;
    span(ram,bottom,static_cast<uint32_t>(n));
    put(ram,fms+12,bottom+static_cast<uint32_t>(n)); return bottom;
}
void guest_frame(uint8_t *ram, uint32_t frame) {
    // flGetFrame 0x124360 -> fmsGetFrame 0x137120, index 0.
    span(ram,frame,8);
    put(ram,frame,read(ram,fms+12)); put(ram,frame+4,0);
}
void bootstrap_memory(uint8_t *ram) {
    // flInitialize 0x134D14..0x134DAC. Arena replaces guest malloc,
    // never a native allocation. fmsInitialize 0x137040 rounds both ends up.
    span(ram,guest_heap,0x1700000);
    std::memset(span(ram,state,0x420),0,0x420);
    const uint32_t end=guest_heap+0x1700000, system=end-0xd00000;
    const uint32_t fields[]={guest_heap,guest_heap,end,guest_heap,system,0x40};
    for (unsigned i=0;i<6;++i) put(ram,fms+4*i,fields[i]);
    put(ram,state+0x3cc,system); put(ram,state+0x3d0,0xd00000);
    // mflInit 0x2D8B60 -> plmemInit 0x137260, 0x3000 descriptors,
    // 16-byte alignment, upward allocation. First 0x6000 bytes reserved.
    std::memset(span(ram,blocks,0x30000),0,0x30000);
    const uint32_t m[]={0x3000,0xcfa000,blocks,1,system+0x6000,system+0x6000,16,0};
    for (unsigned i=0;i<8;++i) put(ram,mgr+4*i,m[i]);
    put(ram,0x3f1f84,0x124340); put(ram,0x3f1f80,0x1183f8);
    // TmpBuffInit 0x124470: two mflRegister(0x80000) calls.
    // plmemRegisterAlign 0x137350..0x1374B8: handles are index+1,
    // descriptors {guest pointer,size,default alignment,0}; no host handles.
    for (unsigned i=0;i<2;++i) {
        uint32_t p=system+0x6000+i*0x80000, d=blocks+i*16;
        put(ram,d,p); put(ram,d+4,0x80000); put(ram,d+8,16);
        put(ram,state+0x3e8+4*i,i+1);
    }
    put(ram,mgr+16,system+0x106000); put(ram,mgr+28,0x100000);
    // Flush 0x124508..0x124554 selects index 0 after the state clear.
    put(ram,state+0x3dc,system+0x6000);
    put(ram,state+0x3e4,system+0x6000);
    put(ram,state+0x3e0,system+0x86000);
    // flInitialize default-mode branch 0x134DB0..0x1350F0:
    // noninterlaced 640x224, CT32 and Z24, pages 64x32.
    const uint32_t mode[]={0,4,0,64,32,0,2240,4,0x30,64,32,4480,0x4b7fff28,6720};
    for (unsigned i=0;i<14;++i) put(ram,state+4*i,mode[i]);
    put(ram,state+0x384,1728); put(ram,state+0x388,1936);
    put(ram,0x3f1f64,640); put(ram,0x3f1f60,224);
    // Synchronize only scalar fields understood by native math/render shims.
    // Guest TmpBuff addresses/handles must not be used by native host_mem.
    std::memcpy(flPs2State,span(ram,state,0x38),0x38);
    std::memcpy(flPs2State+0x384,span(ram,state+0x384,16),16);
    flWidth=640; flHeight=224;
}
namespace {
uint32_t call(uint8_t *ram, R5900Context &c, PS2Runtime &rt, uint32_t fn,
              std::initializer_list<uint32_t> a = {}) {
    return callback(ram, c, rt, fn, a.begin(), static_cast<unsigned>(a.size()));
}
void retry(uint8_t *ram, R5900Context &c, PS2Runtime &rt, uint32_t fn,
           std::initializer_list<uint32_t> a, const char *what) {
    // Original loops forever; the probe bounds it and fails explicitly.
    for (int i = 0; i < 1000; ++i) if (call(ram,c,rt,fn,a)) return;
    throw std::runtime_error(what);
}
void iop_reset(uint8_t *ram, R5900Context &c, PS2Runtime &rt) {
    call(ram,c,rt,0x106648,{0});   // sceSifInitRpc(0)
    call(ram,c,rt,0x10ac30);       // sceSifInitIopHeap
    call(ram,c,rt,0x10cd88,{0});   // sceCdInit(0)
    call(ram,c,rt,0x10d260,{2});   // sceCdMmode(2)
}
}
void bootstrap_iop_gs(uint8_t *ram, R5900Context &c, PS2Runtime &rt) {
    // 0x1350EC..0x135194: SIF/CD init, IOP reboot with image string 0x3C1F70
    // until nonzero, sceSifSyncIop until nonzero, then SIF/CD init again.
    iop_reset(ram,c,rt);
    retry(ram,c,rt,0x10be30,{0x3c1f70},"sceSifRebootIop never succeeded");
    retry(ram,c,rt,0x10bdf8,{},"sceSifSyncIop never completed");
    iop_reset(ram,c,rt);
    call(ram,c,rt,0x107e68);                      // sceFsReset 0x135198
    call(ram,c,rt,0x124020,{0x3c1f90,0,0,0});     // flPS2IopModuleLoad 0x1351B0
    call(ram,c,rt,0x124020,{0x3c1fb0,0,0,0});     // flPS2IopModuleLoad 0x1351C8
    call(ram,c,rt,0x2d9680);                      // ps2McModuleInit 0x1351D0
    call(ram,c,rt,0x2ea090);                      // ps2TamsndModuleInit 0x1351D8
    call(ram,c,rt,0x2ea190);                      // ps2CriadxModuleInit 0x1351E0
    call(ram,c,rt,0x100348);                      // sceGsResetPath 0x1351E8
    call(ram,c,rt,0x1021a0,{1});                  // sceDmaReset(1) 0x1351F0
    // 0x135200..0x135224: flPs2State+0x39C[i] = sceDmaGetChan(i), i<10.
    // Guest channel addresses stay in guest RAM; nothing is mirrored.
    for (uint32_t i = 0; i < 10; ++i) put(ram,state+0x39c+4*i,call(ram,c,rt,0x102178,{i}));
    call(ram,c,rt,0x1038f0);                      // sceVpu0Reset 0x13522C
    // flPs2GIFControl 0x45EDA0 = 2, flPs2VIF1Control 0x45ED70 = 1, each
    // flPS2DmaInitControl(ctl, 0x400, flPS2DmaInterrupt 0x1238C0).
    put(ram,0x45eda0,2); call(ram,c,rt,0x123750,{0x45eda0,0x400,0x1238c0});
    put(ram,0x45ed70,1); call(ram,c,rt,0x123750,{0x45ed70,0x400,0x1238c0});
    // 0x13527C: interlace flag flPs2State+0 selects sceGsResetGraph args.
    const uint32_t inter=read(ram,state);
    if (inter == 0) call(ram,c,rt,0x1001a8,{0,1,2,1});
    else call(ram,c,rt,0x1001a8,{0,1,2,0});
    // 0x1352E4: sceGsSetDefDBuffDc(state+0x50, psm=(s16)state+8, 640, 224,
    // ztest t0=3, zpsm t1=(s16)state+0x20, clear t2=1).
    auto s16=[&](uint32_t a){ int16_t v; std::memcpy(&v,span(ram,a,2),2); return static_cast<uint32_t>(int32_t(v)); };
    R5900Context d=c;
    for (unsigned r=8;r<11;++r) { int64_t v = r==8 ? 3 : r==9 ? int32_t(s16(state+0x20)) : 1; std::memcpy(&d.r[r],&v,8); }
    const uint32_t dc[]={state+0x50,s16(state+8),640,224};
    callback(ram,d,rt,0x101df8,dc,4);
    if (inter == 2 || read(ram,state+4) == 2)
        // 0x1352F8 field-mode DISPFB/XYOFFSET edits and 0x135428 PSM bit edits.
        throw Unimplemented(0x001352f8, "flInitialize: non-default interlace/PSM branch");
    // 0x135498..0x1354AC: clear 8 bytes at state+0x340 and state+0x1D0.
    std::memset(span(ram,state+0x340,8),0,8); std::memset(span(ram,state+0x1d0,8),0,8);
    // 0x1354B0..0x135514 flFrameBuf 0x45F210: +4 width, +8 height, +0x10 0,
    // +0x14 psm word state+4, +0xC width*psm, +0 0.
    constexpr uint32_t fb=0x45f210;
    const uint32_t lo=read(ram,state+0x68), psm=read(ram,state+4);
    put(ram,state+0x394,lo&0xfff); put(ram,state+0x398,(lo>>12)&0x7ff);
    put(ram,fb+4,640); put(ram,fb+8,224); put(ram,fb+0x10,0);
    put(ram,fb+0x14,psm); put(ram,fb+0xc,640*psm); put(ram,fb,0);
    if (psm != 4) throw Unimplemented(0x00135520, "flInitialize: non-32-bit framebuffer format");
    // 0x13565C..0x1356D8 (psm 4): RGBA bit layout 8/16/0xFF, alpha 0x18.
    const uint32_t bits[]={8,0,0xff,8,8,0xff,8,16,0xff,8,0x18,0xff};
    for (unsigned i=0;i<12;++i) put(ram,fb+0x18+4*i,bits[i]);
    // 0x1356DC..0x1356F8, then flPS2VramInit 0x1356F4.
    put(ram,state+0x3c,0); put(ram,state+0x38,1); put(ram,state+0x40,0);
    call(ram,c,rt,0x134460);
    // Mirror only scalar framebuffer/state fields native shims read.
    std::memcpy(flPs2State+0x38,span(ram,state+0x38,12),12);
    std::memcpy(flPs2State+0x394,span(ram,state+0x394,8),8);
}
namespace {
// Probe frame below main's sp while flInitialize waits: +0 caller ra, +4 wait count.
constexpr uint32_t frame_size=16, sync_resume=0x13575c, max_sync=1000;
void sync_wait(uint8_t *ram, R5900Context &c, PS2Runtime &rt) {
    // 0x135754 JAL sceGsSyncV(0): the HLE wait runs on the thread's own context
    // with pc/ra at the original return address 0x13575C. If it blocks, the
    // EeDispatcherTransfer unwinds to EeScheduler::run(), which resumes this
    // thread at 0x13575C with v0 = the field once VBlank arrives.
    const uint32_t sp=word(c,29), n=read(ram,sp+4);
    if (n == max_sync) throw std::runtime_error("sceGsSyncV never reached field 0");
    put(ram,sp+4,n+1);
    int64_t zero=0, ra=sync_resume;
    std::memcpy(&c.r[4],&zero,8); std::memcpy(&c.r[31],&ra,8);
    c.pc=sync_resume; c.in_delay_slot=false;
    if (!rt.hasFunction(0x100b80)) throw Unimplemented(0x100b80, "sceGsSyncV");
    rt.lookupFunction(0x100b80)(ram,&c,&rt);
    flinit_resume(ram,&c,&rt);                    // returned without blocking
}
}
namespace {
// 0x135700..0x135724: the tail JALs and their return addresses (generated
// resume labels). Each runs on main's own context with ra = the original
// return address, where flinit_tail_resume is bound: a callee that blocks or
// is preempted (ADXM_SetupThrd lowers main to 0x18, s77r) unwinds to
// EeScheduler::run() and the thread resumes there, as on hardware.
struct TailCall { uint32_t fn, ret; };
constexpr TailCall tail[]={
    {0x2d96d0,0x135708},                          // ps2McInit
    {0x2ea120,0x135710},                          // ps2TamsndInit
    {0x2ea1c0,0x135718},                          // ps2CriadxInit
    {0x2d8cc0,0x135720},                          // mlPADInitialize
    {0x135c00,0x13572c}};                         // flPS2VramFullClear
void tail_call(uint8_t *ram, R5900Context &c, PS2Runtime &rt, unsigned i) {
    if (i == 4) put(ram,0x3f1f58,100);            // flLoadCount = 100 (delay slot 0x135728)
    if (!rt.hasFunction(tail[i].fn)) throw Unimplemented(tail[i].fn, "flInitialize tail callee");
    int64_t ra=tail[i].ret; std::memcpy(&c.r[31],&ra,8);
    c.pc=tail[i].fn; c.in_delay_slot=false;       // dispatched by the caller's scheduler loop
}
}
void flinit_tail(uint8_t *ram, R5900Context &c, PS2Runtime &rt) {
    const uint32_t sp=word(c,29)-frame_size;
    put(ram,sp,word(c,31)); put(ram,sp+4,0);
    int64_t v=static_cast<int32_t>(sp); std::memcpy(&c.r[29],&v,8);
    put(ram,0x3f1f6c,1);                          // flCTH = 1 (delay slot 0x135704)
    tail_call(ram,c,rt,0);
}
void flinit_tail_resume(uint8_t *ram, R5900Context *cp, PS2Runtime *rtp) {
    R5900Context &c=*cp; PS2Runtime &rt=*rtp;
    unsigned i=0;
    while (i < 5 && tail[i].ret != c.pc) ++i;
    if (i == 5) throw Unimplemented(c.pc, "flInitialize tail resume");
    if (i < 4) { tail_call(ram,c,rt,i+1); return; }
    sync_wait(ram,c,rt);                          // 0x13572C -> 0x135754 sceGsSyncV(0)
}
void flinit_resume(uint8_t *ram, R5900Context *cp, PS2Runtime *rtp) {
    R5900Context &c=*cp; PS2Runtime &rt=*rtp;
    // 0x13575C..0x135764: state+0x38 = v0; loop while nonzero.
    const uint32_t f=word(c,2), sp=word(c,29);
    put(ram,state+0x38,f);
    if (f) { sync_wait(ram,c,rt); return; }
    std::fprintf(stderr,"[recomp] flInitialize: sceGsSyncV field 0 after %u scheduler wait(s)\n",read(ram,sp+4));
    // 0x13576C: sceGsSyncVCallback(interrupt 0x1357C0); VBlank delivery is
    // the scheduler's GsCallback invocation of 0x1357C0.
    call(ram,c,rt,0x101a68,{0x1357c0});
    put(ram,state+0x3c4,0xffffffffu); put(ram,state+0x3c8,0);
    call(ram,c,rt,0x1269a0);                      // flPS2InitRenderState 0x135784
    // 0x13578C..0x1357A0: timer 0 T0_MODE 0x10000810 = 0x80, T0_COUNT 0x10000800 = 0.
    rt.memory().write32(0x10000810,0x80); rt.memory().write32(0x10000800,0);
    std::memcpy(flPs2State+0x38,span(ram,state+0x38,4),4);
    std::memcpy(flPs2State+0x3c4,span(ram,state+0x3c4,8),8);
    const uint32_t ra=read(ram,sp);
    int64_t v=static_cast<int32_t>(sp+frame_size); std::memcpy(&c.r[29],&v,8);
    v=static_cast<int32_t>(ra); std::memcpy(&c.r[31],&v,8);
    result(c,1);                                  // 0x1357A4: return 1
}
}
