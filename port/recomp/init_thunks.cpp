#include "override_abi.h"
#include "guest_bootstrap.h"
#include <cstring>

extern "C" {
float flTan(float);
float flArcTan(float);
float flPow(float, float);
void flPS2SetDispalyXY(int, int);
}
namespace cvs2::recomp {
namespace {
using Fn = PS2Runtime::RecompiledFunction;
void copy(uint8_t *ram, R5900Context *c, PS2Runtime *) {
    uint32_t dest = word(*c, 4), source = word(*c, 5), n = word(*c, 6);
    if (n) std::memcpy(span(ram, dest, n), span(ram, source, n), n);
    result(*c, dest);
}
void compact(uint8_t *, R5900Context *c, PS2Runtime *) {
    // Like host_mem.c: no moving allocations in this profile; void return.
    c->pc = word(*c, 31);
}
void display(uint8_t *, R5900Context *c, PS2Runtime *) {
    flPS2SetDispalyXY(static_cast<int32_t>(word(*c, 4)), static_cast<int32_t>(word(*c, 5)));
    c->pc = word(*c, 31);
}
void tangent(uint8_t *, R5900Context *c, PS2Runtime *) {
    c->f[0] = flTan(c->f[12]); c->pc = word(*c, 31);
}
void arctangent(uint8_t *, R5900Context *c, PS2Runtime *) {
    c->f[0] = flArcTan(c->f[12]); c->pc = word(*c, 31);
}
void power(uint8_t *, R5900Context *c, PS2Runtime *) {
    c->f[0] = flPow(c->f[12], c->f[13]); c->pc = word(*c, 31);
}
// A boundary without a verified guest-layout adapter must fail before calling
// a native shim. flInitialize uses a guest arena and fails at its continuation.
void thunk_flAllocMemory(uint8_t *ram, R5900Context *c, PS2Runtime *) { result(*c, guest_alloc(ram, word(*c,4))); }
void thunk_flGetFrame(uint8_t *ram, R5900Context *c, PS2Runtime *) { guest_frame(ram, word(*c,4)); result(*c,1); }
void thunk_flReleaseFrame(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x00124380, "flReleaseFrame"); }
void thunk_flmatrMakeProjection(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x001246E0, "flmatrMakeProjection"); }
void thunk_flCreateInitMotionSetHandle(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x00125D00, "flCreateInitMotionSetHandle"); }
void thunk_flReleaseInitMotionSetHandle(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x00125D80, "flReleaseInitMotionSetHandle"); }
void thunk_flGetHierarchy(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x00125DA0, "flGetHierarchy"); }
void thunk_flGetHierarchyNum(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x00126080, "flGetHierarchyNum"); }
void thunk_flSetRenderState(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x00126A10, "flSetRenderState"); }
void thunk_flGetRenderState(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x001271C0, "flGetRenderState"); }
void thunk_flCreateClayHandle(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x00128130, "flCreateClayHandle"); }
void thunk_flReleaseClayHandle(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x0012A1E0, "flReleaseClayHandle"); }
void thunk_flCompactClay(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x0012A2B0, "flCompactClay"); }
void thunk_flReleaseTextureHandle(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x00131FA0, "flReleaseTextureHandle"); }
void thunk_flReleasePaletteHandle(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x00132050, "flReleasePaletteHandle"); }
void thunk_flInitialize(uint8_t *ram, R5900Context *, PS2Runtime *) {
    bootstrap_memory(ram);
    // The remaining IOP/GS, framebuffer and render initialization is not implemented.
    // Do not return success for a memory-only bootstrap.
    throw Unimplemented(0x00106648, "flInitialize: sceSifInitRpc continuation (call 0x1350EC)");
}
void thunk_flCreateTextureFromMemory(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x001448D0, "flCreateTextureFromMemory"); }
void thunk_flMeltTransTerminate(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x001452A0, "flMeltTransTerminate"); }
void thunk_flPADACRConf(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x002D8F80, "flPADACRConf"); }
void thunk_flupdate_pad_button_data(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x002D95A0, "flupdate_pad_button_data"); }
void thunk_flupdate_pad_on_cnt(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x002D95F0, "flupdate_pad_on_cnt"); }
void thunk_flCreateTextureFromTIM2_2(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x002DFFE0, "flCreateTextureFromTIM2_2"); }
void thunk_flCreateTextureFromBMP_2(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x002E0230, "flCreateTextureFromBMP_2"); }
void thunk_flCreateTextureFromPIC_2(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x002E0390, "flCreateTextureFromPIC_2"); }
struct Binding { uint32_t address; Fn fn; };
const Binding bindings[] = {
    {0x00124300, copy},
    {0x00124340, thunk_flAllocMemory},
    {0x00124360, thunk_flGetFrame},
    {0x00124380, thunk_flReleaseFrame},
    {0x00124440, compact},
    {0x001246E0, thunk_flmatrMakeProjection},
    {0x00125C20, arctangent},
    {0x00125C90, power},
    {0x00125CF0, tangent},
    {0x00125D00, thunk_flCreateInitMotionSetHandle},
    {0x00125D80, thunk_flReleaseInitMotionSetHandle},
    {0x00125DA0, thunk_flGetHierarchy},
    {0x00126080, thunk_flGetHierarchyNum},
    {0x00126A10, thunk_flSetRenderState},
    {0x001271C0, thunk_flGetRenderState},
    {0x00128080, display},
    {0x00128130, thunk_flCreateClayHandle},
    {0x0012A1E0, thunk_flReleaseClayHandle},
    {0x0012A2B0, thunk_flCompactClay},
    {0x00131FA0, thunk_flReleaseTextureHandle},
    {0x00132050, thunk_flReleasePaletteHandle},
    {0x00134D00, thunk_flInitialize},
    {0x001448D0, thunk_flCreateTextureFromMemory},
    {0x001452A0, thunk_flMeltTransTerminate},
    {0x002D8F80, thunk_flPADACRConf},
    {0x002D95A0, thunk_flupdate_pad_button_data},
    {0x002D95F0, thunk_flupdate_pad_on_cnt},
    {0x002DFFE0, thunk_flCreateTextureFromTIM2_2},
    {0x002E0230, thunk_flCreateTextureFromBMP_2},
    {0x002E0390, thunk_flCreateTextureFromPIC_2},
};
}
void install(PS2Runtime &runtime) {
    for (auto &b : bindings) {
        if (!runtime.replaceFunction(b.address, b.fn))
            throw std::runtime_error("override address outside function table");
    }
}
}
