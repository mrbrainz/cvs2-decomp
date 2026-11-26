// P94 frame pacing. PS2Recomp's EeScheduler already holds each VBlank to a host deadline, but with a fixed
// 16,667 us period (60.00 Hz) chained from boot, so it cannot run at the NTSC field rate and, after a slow stretch,
// runs the missed ticks back to back. This pacer (our code; the library is unedited) sleeps in the guest VBlank
// handler 0x1357C0 until t0 + (tick - k0) / hz. Its period is never shorter than the library's, so the library's
// own deadlines are already past and only this one waits.
//
// Rate: flInitialize calls sceGsResetGraph 0x1001A8 (mode 0, interlace 1, omode 2 = NTSC, ffmode) at
// 0x135298/0x1352B0 (immediates at 0x135288/0x135290; the probe replays it in guest_bootstrap.cpp); a wrapper
// records interlace (a1) and omode (a2, 2 = NTSC, 3 = PAL). The guest text is not in RDRAM, so it is not read there.
// The field rate follows that mode (NTSC interlaced 60000/1001 Hz). With a window open, CVS2_PACE=auto (default)
// locks to the display's refresh rate when it is within 0.1 Hz of the guest rate (a 60.00 Hz display runs the game
// 0.1% fast, every refresh gets a new frame; user decision 2026-11-24); other displays pace at the guest rate.
// CVS2_PACE=guest always uses the guest rate, CVS2_PACE=<hz> a fixed rate, CVS2_PACE=0 turns pacing off.
// More than two periods late: t0 is rebased, so the game slows down instead of catching up in a burst.
// CVS2_PACE_LOG=1 prints a line every 600 ticks (ticks/s, flips/s, sleeps, late ticks, rebases) and, for P95, the
// flip gaps seen at VBlank: host time between new flips (worst, and how many were presented more than one period
// after their guest time, i.e. host gap > (guest ticks + 1) periods: host stalls) and guest ticks between flips
// (worst, and how many flips took more than two ticks: the game's own load pauses), per window and since the first flip.
#include "frame_pacing.h"
#include "override_abi.h"
#include "runtime/ee_scheduler.h"
#include "../tools/override_log.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <thread>

extern "C" double port_gfx_refresh_hz(void);

namespace cvs2::recomp {
namespace {
using Clock = std::chrono::steady_clock;
uint32_t rd32(const uint8_t *ram, uint32_t a) { uint32_t v = 0; std::memcpy(&v, ram + a, 4); return v; }

// sceGsResetGraph(mode, interlace, omode, ffmode) arguments, recorded by the wrapper below; 0 = not called yet.
int gs_interlace = -1, gs_omode = 0;
PS2Runtime::RecompiledFunction guest_resetGraph = nullptr;
void reset_graph(uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    gs_interlace = static_cast<int>(word(*c, 5));
    gs_omode = static_cast<int>(word(*c, 6));
    guest_resetGraph(ram, c, rt);
}
double guest_field_hz() {
    double hz = 60000.0 / 1001.0;
    const char *name = "NTSC";
    if (gs_omode == 3) { hz = gs_interlace ? 50.0 : 49.76; name = "PAL"; }   // PAL progressive: PCSX2's value, UNVERIFIED
    else if (gs_omode == 2 && !gs_interlace) hz = 59.8261;                    // NTSC progressive: PCSX2's value, UNVERIFIED
    else if (gs_omode != 2) name = "unknown, NTSC assumed";
    std::fprintf(stderr, "[pace] guest display mode %s (sceGsResetGraph 0x1001A8 omode %d interlace %d): %.4f Hz\n",
                 name, gs_omode, gs_interlace, hz);
    return hz;
}

struct Pacer {
    enum Mode { Off, Auto, Guest, Fixed } mode = Auto;
    double fixed = 0, guest = 0, hz = 0;
    bool log = false, started = false;
    Clock::time_point t0, win_t;
    uint64_t k0 = 0, win_tick = 0, win_flips = 0;
    unsigned long sleeps = 0, late = 0, rebases = 0;
    double win_sleep = 0, win_late_max = 0;  // seconds slept / worst lateness in the log window
    // P95 flip gaps, sampled at VBlank: host seconds and guest ticks since the previous new flip.
    uint64_t last_flip = 0, last_flip_tick = 0;
    Clock::time_point last_flip_t;
    double win_gap_max = 0, all_gap_max = 0;
    uint64_t win_gap_over = 0, all_gap_over = 0, win_tick_gap_max = 0, all_tick_gap_max = 0, win_tick_over = 0, all_tick_over = 0;
    Pacer() {
        const char *v = std::getenv("CVS2_PACE");
        if (v && (!std::strcmp(v, "0") || !std::strcmp(v, "off"))) mode = Off;
        else if (v && !std::strcmp(v, "guest")) mode = Guest;
        else if (v && *v && std::strcmp(v, "auto")) { fixed = std::atof(v); mode = fixed >= 10 && fixed <= 1000 ? Fixed : Auto; }
        log = std::getenv("CVS2_PACE_LOG") != nullptr;
    }
    double choose() const {
        if (mode == Fixed) return fixed;
        if (mode == Guest) return guest;
        const double disp = port_gfx_refresh_hz();
        return disp > 0 && std::fabs(disp - guest) <= 0.1 ? disp : guest;
    }
};
}

void install_pacing(PS2Runtime &rt) {
    if (!rt.hasFunction(0x001001A8)) return;
    guest_resetGraph = rt.lookupFunction(0x001001A8);
    const struct { uint32_t address; PS2Runtime::RecompiledFunction fn; } b = CVS2_OVR(0x001001A8, reset_graph);
    rt.replaceFunction(b.address, b.fn);
}

void pace_vblank(const uint8_t *, PS2Runtime *rt) {
    static Pacer p;
    if (p.mode == Pacer::Off || !rt) return;
    const uint64_t tick = rt->eeScheduler().currentVSyncTick();
    const auto now = Clock::now();
    if (!p.started) {
        p.started = true;
        p.guest = guest_field_hz();
        p.win_t = now; p.win_tick = tick; p.win_flips = flip_count();
    }
    if (p.hz == 0 || tick % 60 == 0) {  // display may change (window moved); checked once a second
        const double hz = p.choose();
        if (hz != p.hz) {
            std::fprintf(stderr, "[pace] tick %llu: pacing at %.4f Hz (display %.4f Hz, mode %s)\n",
                         static_cast<unsigned long long>(tick), hz, port_gfx_refresh_hz(),
                         p.mode == Pacer::Auto ? "auto" : p.mode == Pacer::Guest ? "guest" : "fixed");
            p.hz = hz; p.t0 = now; p.k0 = tick;
        }
    }
    const auto period = std::chrono::duration<double>(1.0 / p.hz);
    const auto target = p.t0 + std::chrono::duration_cast<Clock::duration>(period * double(tick - p.k0));
    if (now < target) {
        ++p.sleeps; p.win_sleep += std::chrono::duration<double>(target - now).count();
        std::this_thread::sleep_until(target);
    } else {
        p.win_late_max = std::max(p.win_late_max, std::chrono::duration<double>(now - target).count());
        if (now - target > 2 * period) { ++p.rebases; p.t0 = now; p.k0 = tick; }
        else if (now > target) ++p.late;
    }
    if (p.log) {
        const uint64_t fc = flip_count();
        const auto t = Clock::now();
        if (fc != p.last_flip) {
            if (p.last_flip) {
                const double gap = std::chrono::duration<double>(t - p.last_flip_t).count();
                const uint64_t tg = tick - p.last_flip_tick;
                const bool over = gap > double(tg + 1) / p.hz;  // presented more than one vsync after its guest time
                p.win_gap_max = std::max(p.win_gap_max, gap); p.all_gap_max = std::max(p.all_gap_max, gap);
                p.win_gap_over += over; p.all_gap_over += over;
                p.win_tick_gap_max = std::max(p.win_tick_gap_max, tg); p.all_tick_gap_max = std::max(p.all_tick_gap_max, tg);
                p.win_tick_over += tg > 2; p.all_tick_over += tg > 2;
            }
            p.last_flip = fc; p.last_flip_t = t; p.last_flip_tick = tick;
        }
    }
    if (p.log && tick - p.win_tick >= 600) {
        const auto t = Clock::now();
        const double s = std::chrono::duration<double>(t - p.win_t).count();
        const uint64_t f = flip_count();
        std::fprintf(stderr, "[pace] tick %llu: %.3f ticks/s %.3f flips/s, sleeps %lu late %lu rebases %lu, "
                     "mean sleep %.2f ms, worst late %.1f ms\n",
                     static_cast<unsigned long long>(tick), double(tick - p.win_tick) / s, double(f - p.win_flips) / s,
                     p.sleeps, p.late, p.rebases, 1e3 * p.win_sleep / double(tick - p.win_tick), 1e3 * p.win_late_max);
        std::fprintf(stderr, "[pace] tick %llu: flip gap worst %.1f ms (%llu over guest gap + 1 period), worst %llu ticks "
                     "(%llu flips over 2 ticks); since start worst %.1f ms (%llu over), %llu ticks (%llu over)\n",
                     static_cast<unsigned long long>(tick), 1e3 * p.win_gap_max, (unsigned long long)p.win_gap_over,
                     (unsigned long long)p.win_tick_gap_max, (unsigned long long)p.win_tick_over, 1e3 * p.all_gap_max,
                     (unsigned long long)p.all_gap_over, (unsigned long long)p.all_tick_gap_max, (unsigned long long)p.all_tick_over);
        p.win_t = t; p.win_tick = tick; p.win_flips = f; p.win_sleep = 0; p.win_late_max = 0;
        p.win_gap_max = 0; p.win_gap_over = 0; p.win_tick_gap_max = 0; p.win_tick_over = 0;
    }
}
}
