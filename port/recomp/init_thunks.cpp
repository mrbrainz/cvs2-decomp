#include "runtime/ee_scheduler.h"
#include "override_abi.h"
#include "disc_image.h"
#include "../tools/override_log.h"
#include "guest_bootstrap.h"
#include "frame_pacing.h"
#include <atomic>
#include <string>
#include <vector>
#include <array>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <cstdlib>

extern "C" {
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
void thunk_flMeltTransTerminate(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    // 0x1452A0 (src/st09.c): flReleaseSSHandle(pl_mt[4]); flReleaseSSHandle(pl_mt[9]); zero both.
    // pl_mt = 0x4706B0, so the handles are 0x4706C0 / 0x4706D4, created by flMeltTransInitialize via
    // guest flCreateSSHandle 0x121570 (flib system-memory handles, not the probe arena). P55: release
    // non-null handles through the guest flReleaseSSHandle 0x121820 (was misread as newlib free).
    for (uint32_t a : {0x4706c0u, 0x4706d4u}) {
        uint32_t p; std::memcpy(&p, span(ram, a, 4), 4);
        if (p) { std::fprintf(stderr, "[melt] release SS handle %#x (%#x)\n", p, a); callback(ram, *c, *rt, 0x00121820, &p, 1); }
        std::memset(span(ram, a, 4), 0, 4);
    }
    c->pc = word(*c, 31);
}
void thunk_flMeltTrans(uint8_t *, R5900Context *c, PS2Runtime *) {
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
// P51 (P45-P47): stock PS2Recomp's VIF1 interpreter mis-handles CvS2 texture uploads. flPS2VIF1MakeLoadImage
// 0x123290 emits per chunk (0x80 bytes): +0x00 CNT qwc 6 [FLUSHA; DIRECTHL 6] carrying an A+D setup (giftag +
// BITBLTBUF/TRXPOS/TRXREG/TRXDIR) whose last qword (+0x60) is the IMAGE giftag, then +0x70 REF qwc n -> pixels
// [NOP; DIRECTHL n]. The library feeds the REF tag's two VIFcodes to the open IMAGE as pixel bytes, so every
// upload lands 8 bytes late (palette rotated by 2 entries, wrong colours). Without editing the library each
// chunk is rewritten so the IMAGE giftag travels in the same DIRECTHL as its pixels:
//   +0x00 CNT qwc 5 [FLUSHA; DIRECTHL 5]               (setup only)
//   +0x60 REF qwc n+1 -> giftag+pixels [NOP; DIRECTHL n+1]
//   +0x70 CNT qwc 0 [NOP; NOP]
// giftag+pixels: zero-copy at src-16, where the giftag is written only while sceDmaSend runs (the stock stub
// processes the chain synchronously) and the original 16 bytes are restored right after, so game code never
// sees them; when src-16 lies inside another pending upload's pixels (later chunks of one texture) the chunk
// is copied to a staging ring in guest RAM 0x1F40000..0x1FB0000 instead (above the game heap 0x800000+0x1700000,
// below the stack; all zero in the fight RAM dump, UNVERIFIED as permanently free).
std::atomic<uint64_t> flips{0};
Fn guest_makeLoadImage = nullptr, guest_dmaSend = nullptr;
constexpr uint32_t kStageBase = 0x1F40000, kStageEnd = 0x1FB0000;
uint32_t stage_next = kStageBase;
struct GiftagFix { uint32_t at, pixLo, pixHi; uint8_t tag[16]; uint64_t flip; };
std::vector<GiftagFix> giftag_fixes;
void make_load_image(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    const uint32_t pkt = word(*c, 4);
    guest_makeLoadImage(ram, c, rt);
    auto rd64 = [&](uint32_t a) { uint64_t v; std::memcpy(&v, span(ram, a, 8), 8); return v; };
    auto wr64 = [&](uint32_t a, uint64_t v) { std::memcpy(span(ram, a, 8), &v, 8); };
    auto rd32 = [&](uint32_t a) { uint32_t v; std::memcpy(&v, span(ram, a, 4), 4); return v; };
    auto wr32 = [&](uint32_t a, uint32_t v) { std::memcpy(span(ram, a, 4), &v, 4); };
    const uint64_t now = flips.load(std::memory_order_relaxed);
    giftag_fixes.erase(std::remove_if(giftag_fixes.begin(), giftag_fixes.end(),
                                      [&](const GiftagFix &f) { return f.flip + 4 < now; }), giftag_fixes.end());
    for (uint32_t ch = pkt, k = 0; k < 64; ch += 0x80, ++k) {  // chunks are consecutive; stop at the first non-match
        const uint64_t cnt = rd64(ch), image = rd64(ch + 0x60), ref = rd64(ch + 0x70);
        const uint32_t n = static_cast<uint32_t>(ref & 0xffffu);
        const bool match = ((cnt >> 28) & 7) == 1 && (cnt & 0xffff) == 6 && rd32(ch + 0xc) == 0x51000006u &&
                           ((image >> 58) & 3) == 2 && ((ref >> 28) & 7) == 3 && n != 0 && n < 0xffffu &&
                           rd32(ch + 0x7c) == (0x51000000u | n) && (image & 0x7fffu) == n;
        if (!match) break;
        const uint32_t src = static_cast<uint32_t>(ref >> 32) & 0x7ffffff0u, at = src - 16;
        bool conflict = at < 0x100000u;
        for (const GiftagFix &f : giftag_fixes)
            if ((at + 16 > f.pixLo && at < f.pixHi) || (f.at + 16 > src && f.at < src + n * 16)) conflict = true;
        uint32_t dst = 0;
        if (!conflict) {
            GiftagFix f{at, src, src + n * 16, {}, now};
            std::memcpy(f.tag, span(ram, ch + 0x60, 16), 16);
            giftag_fixes.push_back(f);
            dst = at;
        } else {
            const uint32_t bytes = (n + 1) * 16;
            if (bytes > kStageEnd - kStageBase) continue;  // leave as built
            if (stage_next + bytes > kStageEnd) stage_next = kStageBase;
            dst = stage_next;
            stage_next += bytes;
            std::memcpy(span(ram, dst, 16), span(ram, ch + 0x60, 16), 16);
            std::memcpy(span(ram, dst + 16, n * 16), span(ram, src, n * 16), n * 16);
        }
        wr64(ch, (cnt & ~uint64_t(0xffff)) | 5u); wr32(ch + 0xc, 0x51000005u);
        wr64(ch + 0x60, (uint64_t(dst) << 32) | (3ull << 28) | (n + 1)); wr32(ch + 0x68, 0); wr32(ch + 0x6c, 0x51000000u | (n + 1));
        wr64(ch + 0x70, 1ull << 28); wr32(ch + 0x78, 0); wr32(ch + 0x7c, 0);
    }
}
// sceDmaSend 0x1024C8 wrapper: place the pending giftags, run the stock stub, restore the original bytes.
void dma_send(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    if (giftag_fixes.empty()) return guest_dmaSend(ram, c, rt);
    std::vector<std::array<uint8_t, 16>> saved(giftag_fixes.size());
    for (size_t i = 0; i < giftag_fixes.size(); ++i) {
        std::memcpy(saved[i].data(), span(ram, giftag_fixes[i].at, 16), 16);
        std::memcpy(span(ram, giftag_fixes[i].at, 16), giftag_fixes[i].tag, 16);
    }
    guest_dmaSend(ram, c, rt);
    for (size_t i = giftag_fixes.size(); i-- > 0;)
        std::memcpy(span(ram, giftag_fixes[i].at, 16), saved[i].data(), 16);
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
void vblank_interrupt(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    rt->memory().gs().csr.fetch_or(kCsrVsint);
    pace_vblank(ram, rt);  // P94: hold this VBlank to the host clock before the guest handler runs
    guest_interrupt(ram, c, rt);
}
// P93 idle vsync wait. Every flFlip 0x1358F0 polls GS CSR VSINT at 0x1359D4..0x1359F8 until the VBlank
// handler sets it (an earlier spin at 0x135940 runs only while flPs2State+0x40 0x45EE10 is set). Each pass
// charges the EE scheduler 32 cycles and steps the IOP a few cycles, which is most of the fight's vsync
// wait (P50). The spin has no call before it (flPs2State 0x45EDD0 is 0 in menus and fights), so the last
// call, flPS2DmaWait 0x123EA0 (return 0x135908), posts a no-op Dmac event: the spin's first backward
// branch checkpoint then returns to the dispatcher at 0x1359D4, as the VBlank-deadline checkpoint does
// today (flFlip returns early and on_flip_post runs before VBlankStart is processed), and the override of
// that slot runs. When the spin is certain (VSINT clear, no VBlank since flFlip entry, and no other EE
// thread ready, since the spin would starve it), the thread waits for the next VBlank through the public
// eeWaitVSyncTicks: the scheduler idles, charges the cycles up to the VBlank deadline in one step and
// resumes at 0x1359D4, where the generated body's VSINT check then passes as after the spin.
// CVS2_IDLE_VSYNC=0 keeps the spin; CVS2_IDLE_VSYNC_LOG=1 prints how often each condition kept it.
Fn guest_dmaWait = nullptr, guest_spin = nullptr;
uint64_t flip_tick = 0;
bool spin_armed = false, spin_resume = false;
bool idle_vsync_enabled() {
    static const bool enabled = [] { const char *v = std::getenv("CVS2_IDLE_VSYNC"); return !v || std::strcmp(v, "0"); }();
    return enabled;
}
bool other_thread_ready(EeScheduler &ee) {
    const int self = ee.currentThreadId();
    for (int id = EeScheduler::kMainThreadId; id <= EeScheduler::kLastThreadId; ++id) {
        if (id == self) continue;
        const GuestThread *t = ee.thread(id);
        if (t && t->status == EeThreadStatus::Ready) return true;
    }
    return false;
}
void dma_wait(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    guest_dmaWait(ram, c, rt);
    if (!idle_vsync_enabled() || c->pc != 0x00135908u) return;
    spin_armed = true;
    rt->postEeEvent(EeEvent{EeEventType::Dmac, 0, 0});
}
void vsync_spin(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    static const bool log = std::getenv("CVS2_IDLE_VSYNC_LOG") != nullptr;
    static unsigned long seen, waits, vsint, tick, ready;
    if (spin_armed && !spin_resume) {
        spin_armed = false;
        EeScheduler &ee = rt->eeScheduler();
        if (log && ++seen % 600 == 0)
            std::fprintf(stderr, "[idle-vsync] flips %llu waited %lu kept: vsint %lu tick %lu ready %lu\n",
                         static_cast<unsigned long long>(flips.load()), waits, vsint, tick, ready);
        if (rt->memory().gs().csr.load() & kCsrVsint) ++vsint;
        else if (ee.currentVSyncTick() != flip_tick) ++tick;
        else if (other_thread_ready(ee)) ++ready;
        else {
            ++waits;
            spin_resume = true;
            rt->eeWaitVSyncTicks(1, 0x001359D4u);
        }
    }
    spin_resume = false;
    guest_spin(ram, c, rt);
}
// P109 no IOP modules. The game loads ten IRX modules through sceSifLoadModule 0x10B930 before its first
// flip. Its pad, memory-card, disc and SIF calls are PS2Recomp host handlers (scePad*, sceMc*, sceCd*,
// sceSif* stubs), and the sound driver is our HLE (P05), so after boot no module is used, yet the IOP
// scheduler rescans every module thread at each EE checkpoint (P50, P93). Boot needs two of them: CRI's
// DTX_Init 0x2F92D8 (library asm) waits for the CRI_ADXI server, which runs on LIBSD. Those two load and
// are stopped at flip 1 with the public stopIopModule (threads and RPC servers end); every other module
// gets a fresh positive id without loading. When the sound HLE is not bound (CVS2_SOUND=0, player
// --audio off) the guest sound bodies use the IOP sound driver, so the sound modules load and stay.
// CVS2_IOP_MODULES=all loads and keeps every module as before.
Fn guest_sifLoadModule = nullptr;
bool sound_hle_active = false;
std::vector<std::pair<std::string, int32_t>> boot_modules;
bool path_has(const std::string &path, std::initializer_list<const char *> names) {
    for (const char *n : names) if (path.find(n) != std::string::npos) return true;
    return false;
}
bool load_all_modules() {
    static const bool all = [] { const char *v = std::getenv("CVS2_IOP_MODULES"); return v && !std::strcmp(v, "all"); }();
    return all;
}
// P97: from a disc image the runtime cannot open cdrom0: IRX paths (its IOP reads them as host files under the
// CD root), so the module is read from the image into a borrowed guest RAM window, loaded with the public
// loadIopModuleBuffer, and the window is restored. sceSifLoadModule 0x10B930 is a runtime stub, so this is the
// same load minus the runtime's SIF reference table (we stop boot modules by id, stop_boot_modules).
constexpr uint32_t kIrxWindow = 0x01800000u, kIrxWindowSize = 0x00080000u;
void load_module(uint8_t *ram, R5900Context *c, PS2Runtime *rt, const std::string &name) {
    const std::string &image = disc_image_path();
    if (image.empty() || name.empty()) return guest_sifLoadModule(ram, c, rt);
    std::vector<uint8_t> irx;
    try { irx = read_disc_file(image, name); } catch (const std::exception &e) {
        std::fprintf(stderr, "[iop] %s\n", e.what());
        return result(*c, static_cast<uint32_t>(-1));
    }
    if (irx.size() > kIrxWindowSize) return result(*c, static_cast<uint32_t>(-1));
    const uint32_t argc_ = word(*c, 5), argv_ = word(*c, 6);
    std::vector<uint8_t> args;
    if (argc_) { const uint8_t *a = span(ram, argv_, argc_); args.assign(a, a + argc_); }
    uint8_t *window = span(ram, kIrxWindow, kIrxWindowSize);
    std::vector<uint8_t> saved(window, window + irx.size());
    std::memcpy(window, irx.data(), irx.size());
    const auto loaded = rt->loadIopModuleBuffer(kIrxWindow, args.empty() ? nullptr : args.data(),
                                                static_cast<uint32_t>(args.size()));
    std::memcpy(window, saved.data(), saved.size());
    std::fprintf(stderr, "[iop] %s from the disc image: id %d\n", name.c_str(), loaded.moduleId);
    result(*c, loaded.handled && loaded.moduleId > 0 ? static_cast<uint32_t>(loaded.moduleId) : static_cast<uint32_t>(-1));
}
void sif_load_module(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    static int32_t next_id = 0x100;
    const uint32_t path = word(*c, 4), ret = word(*c, 31);
    std::string name;
    if (in_ram(path)) {
        const char *s = reinterpret_cast<const char *>(ram + (path & 0x01FFFFFFu));
        name.assign(s, strnlen(s, 128));
    }
    const bool sound = path_has(name, {"LIBSD.IRX", "MODHSYN.IRX", "MODMIDI.IRX", "MODMSIN.IRX", "TSNDDRV.IRX", "CRI_ADXI.IRX"});
    if (load_all_modules() || name.empty() || (sound && !sound_hle_active))
        return load_module(ram, c, rt, name);
    if (path_has(name, {"LIBSD.IRX", "CRI_ADXI.IRX"})) {
        load_module(ram, c, rt, name);
        if (c->pc == ret) boot_modules.emplace_back(name, static_cast<int32_t>(word(*c, 2)));
        return;
    }
    std::fprintf(stderr, "[iop] skipped module %s (P109, id %d)\n", name.c_str(), next_id);
    result(*c, static_cast<uint32_t>(next_id++));
}
void stop_boot_modules(PS2Runtime *rt) {
    int stopped = 0;
    for (const auto &[name, id] : boot_modules) {
        int32_t r = 0;
        if (id > 0 && rt->stopIopModule(id, &r)) ++stopped;
        else std::fprintf(stderr, "[iop] could not stop %s (id %d)\n", name.c_str(), id);
    }
    if (boot_modules.empty()) return;
    const auto d = rt->iopDebugSnapshot();
    std::fprintf(stderr, "[iop] stopped %d boot-only modules (P109): %u modules, %u threads, %u rpc servers left\n",
                 stopped, d.emulatorLoadedModules, d.emulatorThreads, d.emulatorRpcServers);
}
void flip(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    rt->memory().gs().csr.fetch_and(~kCsrVsint);
    uint64_t n = flips.fetch_add(1, std::memory_order_relaxed) + 1;
    flip_tick = rt->eeScheduler().currentVSyncTick();
    spin_armed = false;
    if (n == 1) stop_boot_modules(rt);
    if (on_flip) on_flip(n);
    guest_flFlip(ram, c, rt);
    if (on_flip_post) on_flip_post(n, rt);
}
struct Binding { uint32_t address; Fn fn; };
const Binding bindings[] = {
    CVS2_OVR(0x00124300, copy),
    CVS2_OVR(0x00124340, thunk_flAllocMemory),
    CVS2_OVR(0x00124360, thunk_flGetFrame),
    // P07: flArcTan 0x125C20, flPow 0x125C90 and flTan 0x125CF0 run as guest code (j atanf/powf/tanf, newlib
    // single precision) so results are the PS2's bit for bit and do not depend on the host libm.
    CVS2_OVR(0x00125CC0, square_root),
    CVS2_OVR(0x00128080, display),
    CVS2_OVR(0x00134D00, thunk_flInitialize),
    CVS2_OVR(0x00135708, flinit_tail_resume),             // flInitialize tail JAL return addresses
    CVS2_OVR(0x00135710, flinit_tail_resume),
    CVS2_OVR(0x00135718, flinit_tail_resume),
    CVS2_OVR(0x00135720, flinit_tail_resume),
    CVS2_OVR(0x0013572C, flinit_tail_resume),
    CVS2_OVR(0x0013575C, flinit_resume),                  // sceGsSyncV return address
    CVS2_OVR(0x001452A0, thunk_flMeltTransTerminate),
    // 0x1452E0 flMeltTransUpdate runs as guest code (P54): it calls flUpdateSSSystem 0x121920, which ages the
    // flTransSS sprite cache; the old no-op stub never freed entries, so fighter sprites vanished once it filled.
    CVS2_OVR(0x002E0230, thunk_flCreateTextureFromBMP_2),
    CVS2_OVR(0x002E0390, thunk_flCreateTextureFromPIC_2),
};
}
void install(PS2Runtime &runtime) {
    if (runtime.hasFunction(0x001357C0) && runtime.hasFunction(0x001358F0)) {  // closure loaded
        guest_flMemcpy = runtime.lookupFunction(0x00124300);
        guest_interrupt = runtime.lookupFunction(0x001357C0);
        guest_flFlip = runtime.lookupFunction(0x001358F0);
        { const Binding b_ = CVS2_OVR(0x001357C0, vblank_interrupt); runtime.replaceFunction(b_.address, b_.fn); }
        { const Binding b_ = CVS2_OVR(0x001358F0, flip); runtime.replaceFunction(b_.address, b_.fn); }
        if (runtime.hasFunction(0x0010B930)) {  // P109 no IOP modules
            guest_sifLoadModule = runtime.lookupFunction(0x0010B930);
            { const Binding b_ = CVS2_OVR(0x0010B930, sif_load_module); runtime.replaceFunction(b_.address, b_.fn); }
        }
        if (runtime.hasFunction(0x00123EA0)) {  // P93 idle vsync wait
            guest_dmaWait = runtime.lookupFunction(0x00123EA0);
            guest_spin = runtime.lookupFunction(0x001359D4);
            { const Binding b_ = CVS2_OVR(0x00123EA0, dma_wait); runtime.replaceFunction(b_.address, b_.fn); }
            { const Binding b_ = CVS2_OVR(0x001359D4, vsync_spin); runtime.replaceFunction(b_.address, b_.fn); }
        }
    }
    if (runtime.hasFunction(0x00123290)) {
        guest_makeLoadImage = runtime.lookupFunction(0x00123290);
        { const Binding b_ = CVS2_OVR(0x00123290, make_load_image); runtime.replaceFunction(b_.address, b_.fn); }
    }
    if (runtime.hasFunction(0x001024C8)) {
        guest_dmaSend = runtime.lookupFunction(0x001024C8);
        { const Binding b_ = CVS2_OVR(0x001024C8, dma_send); runtime.replaceFunction(b_.address, b_.fn); }
    }
    if (runtime.hasFunction(0x00101DF8)) {
        guest_setDefDBuffDc = runtime.lookupFunction(0x00101DF8);
        { const Binding b_ = CVS2_OVR(0x00101DF8, set_def_dbuff_dc); runtime.replaceFunction(b_.address, b_.fn); }
    }
    install_pacing(runtime);  // P94
    for (auto &b : bindings) {
        if (!runtime.replaceFunction(b.address, b.fn))
            throw std::runtime_error("override address outside function table");
    }
}
void (*on_flip)(uint64_t) = nullptr;
void set_sound_hle(bool active) { sound_hle_active = active; }
void (*on_flip_post)(uint64_t, PS2Runtime *) = nullptr;
uint64_t flip_count() { return flips.load(std::memory_order_relaxed); }
}

namespace cvs2::recomp {
// P07 self-test (CVS2_FPU_TEST=file): "w ADDR VALUE" writes a guest word, "m ADDR EXPECT" checks one; any other
// line "ADDR F12 F13 [EXPECT [A0]]" (hex) calls the guest function at ADDR
// with f12/f13 and prints f0; EXPECT (from PCSX2) is compared bit for bit. Exit 0 only if all expected match.
int fpu_test(PS2Runtime &rt, uint8_t *ram, const char *path) {
    FILE *in = std::fopen(path, "r");
    if (!in) { std::perror(path); return 2; }
    char line[256]; int bad = 0, n = 0;
    while (std::fgets(line, sizeof line, in)) {
        unsigned ma, mv;
        if (std::sscanf(line, "w %x %x", &ma, &mv) == 2) { std::memcpy(ram + ma, &mv, 4); continue; }  // guest RAM write
        if (std::sscanf(line, "m %x %x", &ma, &mv) == 2) {                                             // guest RAM check
            unsigned got; std::memcpy(&got, ram + ma, 4); ++n; bad += got != mv;
            std::printf("m %08x -> %08x%s\n", ma, got, got == mv ? " ok" : " MISMATCH");
            continue;
        }
        unsigned addr, a, b, want, a0 = 0; int k = std::sscanf(line, "%x %x %x %x %x", &addr, &a, &b, &want, &a0);
        if (k < 3) continue;
        if (!rt.hasFunction(addr)) { std::printf("%08x missing\n", addr); ++bad; continue; }
        R5900Context c{};
        uint32_t sp = 0x1fff000, gp = 0x3f7c70;
        std::memcpy(&c.r[29], &sp, 4); std::memcpy(&c.r[28], &gp, 4);
        std::memcpy(&c.f[12], &a, 4); std::memcpy(&c.f[13], &b, 4);
        uint64_t sa0 = int64_t(int32_t(a0)); std::memcpy(&c.r[4], &sa0, 8);
        c.pc = addr;
        rt.lookupFunction(addr)(ram, &c, &rt);
        unsigned got; std::memcpy(&got, &c.f[0], 4); ++n;
        bool ok = k < 4 || got == want; bad += !ok;
        std::printf("%08x %08x %08x -> %08x%s\n", addr, a, b, got, k < 4 ? "" : ok ? " ok" : " MISMATCH");
        if (k == 5 && a0 >= 0x1000 && a0 < 0x2000000) {  // A0 as an out pointer: show its first two words
            uint32_t w[2]; std::memcpy(w, ram + a0, 8); std::printf("  [a0] %08x %08x v0 %08x\n", w[0], w[1], word(c, 2));
        }
    }
    std::fclose(in);
    std::printf("fpu_test: %d cases, %d bad\n", n, bad);
    return bad ? 1 : 0;
}
}
