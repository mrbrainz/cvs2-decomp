#include "override_abi.h"
#include "guest_bootstrap.h"
#include <atomic>
#include <cstring>

extern "C" {
float flTan(float);
float flArcTan(float);
float flPow(float, float);
float flSqrt(float);
void flPS2SetDispalyXY(int, int);
}
namespace cvs2::recomp {
namespace {
using Fn = PS2Runtime::RecompiledFunction;
Fn guest_flMemcpy = nullptr;
bool in_ram(uint32_t a) { return a && ((a & 0xe0000000u) == 0 || (a & 0xc0000000u) == 0x80000000u); }
void copy(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    uint32_t dest = word(*c, 4), source = word(*c, 5), n = word(*c, 6);
    // s79r3: flps0F00 0x126674 copies to scratchpad 0x70000000; leave non-RAM spans
    // to the generated body, which goes through the runtime's memory map.
    if (n && guest_flMemcpy && !(in_ram(dest) && in_ram(source))) return guest_flMemcpy(ram, c, rt);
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
void square_root(uint8_t *, R5900Context *c, PS2Runtime *) {
    c->f[0] = flSqrt(c->f[12]); c->pc = word(*c, 31);
}
// A boundary without a verified guest-layout adapter must fail before calling
// a native shim. flInitialize uses a guest arena and fails at its continuation.
void thunk_flAllocMemory(uint8_t *ram, R5900Context *c, PS2Runtime *) { result(*c, guest_alloc(ram, word(*c,4))); }
void thunk_flGetFrame(uint8_t *ram, R5900Context *c, PS2Runtime *) { guest_frame(ram, word(*c,4)); result(*c,1); }
void thunk_flInitialize(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    bootstrap_memory(ram);
    bootstrap_iop_gs(ram, *c, *rt);
    flinit_tail(ram, *c, *rt);                    // continues on the thread; returns 1 via flinit_resume
}
void thunk_flMeltTransTerminate(uint8_t *ram, R5900Context *c, PS2Runtime *) {
    // 0x1452A0 (JAL Texture_Init 0x145078): free(0x4706C0), free(0x4706D4)
    // via newlib free 0x121820, then zero both. The probe arena replaces
    // guest malloc, so only the never-allocated (null) case is accepted.
    for (uint32_t a : {0x4706c0u, 0x4706d4u}) {
        uint32_t p; std::memcpy(&p, span(ram, a, 4), 4);
        if (p) throw Unimplemented(0x00121820, "flMeltTransTerminate: free of a guest malloc block");
    }
    c->pc = word(*c, 31);
}
void thunk_flMeltTrans(uint8_t *, R5900Context *c, PS2Runtime *) {
    c->pc = word(*c, 31);
}
void thunk_flMeltTransUpdate(uint8_t *, R5900Context *c, PS2Runtime *) {
    c->pc = word(*c, 31);
}
// P51 (P33): PS2Recomp's sceGsSetDefDBuffDc stub places frame buffer 1 at the Z-buffer address, so
// buffer 1 is drawn over Z. The SDK places it right after frame buffer 0 (one frame of pages; 640x224
// PSMCT32 = 0x70, as seen in the PCSX2 GS dump). Run the stock stub, then move buffer 1 in what it wrote:
// disp[0].dispfb (env+16) and the FRAME_1/FRAME_2 A+D pairs (reg 0x4C/0x4D) that have a non-zero FBP.
// The library itself is never edited.
Fn guest_setDefDBuffDc = nullptr;
void set_def_dbuff_dc(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    const uint32_t env = word(*c, 4), psm = word(*c, 5) & 0x3fu;
    uint32_t w = word(*c, 6), h = word(*c, 7);
    if (!w) w = 640;
    if (!h) h = 448;
    guest_setDefDBuffDc(ram, c, rt);
    const bool bits16 = psm == 0x02 || psm == 0x0a || psm == 0x32 || psm == 0x3a;
    const uint64_t pages = uint64_t((w + 63) / 64) * ((h + (bits16 ? 63u : 31u)) / (bits16 ? 64u : 32u));
    auto fix = [&](uint32_t a) {
        uint64_t v; std::memcpy(&v, span(ram, a, 8), 8);
        if ((v & 0x1ffu) == 0) return;
        v = (v & ~uint64_t(0x1ff)) | (pages & 0x1ffu);
        std::memcpy(span(ram, a, 8), &v, 8);
    };
    fix(env + 16);  // disp[0].dispfb: the display shows buffer 1 while buffer 0 is drawn
    for (uint32_t off = 40 * 2; off + 16 <= 0x330; off += 16) {  // sizeof(sceGsDBuffDc) = 0x330
        uint64_t reg; std::memcpy(&reg, span(ram, env + off + 8, 8), 8);
        if (reg == 0x4c || reg == 0x4d) fix(env + off);
    }
}
void thunk_flCreateTextureFromBMP_2(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x002E0230, "flCreateTextureFromBMP_2"); }
void thunk_flCreateTextureFromPIC_2(uint8_t *, R5900Context *, PS2Runtime *) { throw Unimplemented(0x002E0390, "flCreateTextureFromPIC_2"); }
// s79r3 VSINT workaround (PS2Recomp untouched): its VBlankStart event never sets
// GS CSR VSINT (bit 3) and its CSR write-one-to-clear mask is 0x3, so flFlip's
// `sd 8` at 0x135974 sets VSINT instead of clearing it. The VBlank handler
// `interrupt` 0x1357C0 sets VSINT; flFlip clears it on entry, so its wait at
// 0x135940..0x135968 lasts until the next VBlank. Real hardware latches VSINT
// from the last clear instead (UNVERIFIED whether the game relies on that).
constexpr uint64_t kCsrVsint = 0x8;
Fn guest_interrupt = nullptr, guest_flFlip = nullptr;
std::atomic<uint64_t> flips{0};
void vblank_interrupt(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    rt->memory().gs().csr.fetch_or(kCsrVsint);
    guest_interrupt(ram, c, rt);
}
void flip(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    rt->memory().gs().csr.fetch_and(~kCsrVsint);
    uint64_t n = flips.fetch_add(1, std::memory_order_relaxed) + 1;
    if (on_flip) on_flip(n);
    guest_flFlip(ram, c, rt);
    if (on_flip_post) on_flip_post(n, rt);
}
struct Binding { uint32_t address; Fn fn; };
const Binding bindings[] = {
    {0x00124300, copy},
    {0x00124340, thunk_flAllocMemory},
    {0x00124360, thunk_flGetFrame},
    {0x00125C20, arctangent},
    {0x00125C90, power},
    {0x00125CC0, square_root},
    {0x00125CF0, tangent},
    {0x00128080, display},
    {0x00134D00, thunk_flInitialize},
    {0x00135708, flinit_tail_resume},             // flInitialize tail JAL return addresses
    {0x00135710, flinit_tail_resume},
    {0x00135718, flinit_tail_resume},
    {0x00135720, flinit_tail_resume},
    {0x0013572C, flinit_tail_resume},
    {0x0013575C, flinit_resume},                  // sceGsSyncV return address
    {0x001452A0, thunk_flMeltTransTerminate},
    {0x001452E0, thunk_flMeltTransUpdate},
    {0x002E0230, thunk_flCreateTextureFromBMP_2},
    {0x002E0390, thunk_flCreateTextureFromPIC_2},
};
}
void install(PS2Runtime &runtime) {
    if (runtime.hasFunction(0x001357C0) && runtime.hasFunction(0x001358F0)) {  // closure loaded
        guest_flMemcpy = runtime.lookupFunction(0x00124300);
        guest_interrupt = runtime.lookupFunction(0x001357C0);
        guest_flFlip = runtime.lookupFunction(0x001358F0);
        runtime.replaceFunction(0x001357C0, vblank_interrupt);
        runtime.replaceFunction(0x001358F0, flip);
    }
    if (runtime.hasFunction(0x00101DF8)) {
        guest_setDefDBuffDc = runtime.lookupFunction(0x00101DF8);
        runtime.replaceFunction(0x00101DF8, set_def_dbuff_dc);
    }
    for (auto &b : bindings) {
        if (!runtime.replaceFunction(b.address, b.fn))
            throw std::runtime_error("override address outside function table");
    }
}
void (*on_flip)(uint64_t) = nullptr;
void (*on_flip_post)(uint64_t, PS2Runtime *) = nullptr;
uint64_t flip_count() { return flips.load(std::memory_order_relaxed); }
}
