#include "guest_bootstrap.h"
#include <cstring>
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
}
