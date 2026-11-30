#include "gs_gpu.h"
#include "runtime/ee_scheduler.h"
#include "vu1_native.h"
#include "override_abi.h"
#include "disc_image.h"
#include "texpack.h"
#include "gs_worker.h"
#include "runtime/gs/gs_cpu_backend.h"
#include "guest_bootstrap.h"
#include "Stubs/Pad.h"
#include "port_gfx.h"
#include "game_config.h"
extern "C" void port_snd_render(int16_t *out, int frames);  // port/shims/host_snd.c (P101 capture)
extern "C" {
void port_pad_poll(void);
unsigned port_pad_buttons(int port);
void port_pad_analog(int port, unsigned char out[4]);
int port_pad_quit_requested(void);
}
#include "runtime/gs/gs_frontend.h"
#include "stb_image_write.h"
// ELF32 program headers (System V ABI); no dependency on a platform elf.h.
#include <cstdint>
#include <cfenv>
struct Elf32_Ehdr {
    uint8_t e_ident[16]; uint16_t e_type, e_machine; uint32_t e_version,
    e_entry, e_phoff, e_shoff, e_flags; uint16_t e_ehsize, e_phentsize,
    e_phnum, e_shentsize, e_shnum, e_shstrndx;
};
struct Elf32_Phdr { uint32_t p_type, p_offset, p_vaddr, p_paddr,
    p_filesz, p_memsz, p_flags, p_align; };
constexpr unsigned EM_MIPS=8, PT_LOAD=1;
static_assert(sizeof(Elf32_Ehdr)==52 && sizeof(Elf32_Phdr)==32);
#include <fstream>
#include <filesystem>
#include <iostream>
#include <vector>
#include <cstring>
#include <limits>
#include <atomic>
#include <chrono>
#include <thread>
#include <string>
#include <cstdio>
#include <algorithm>
#include <cstdlib>
#include <csignal>
#include <ctime>
#include <mutex>

#ifdef CVS2_GAME
constexpr bool game_mode = true;
#else
constexpr bool game_mode = false;
#endif

extern const uint32_t g_ps2RecompiledFunctionTableBase = 0x100000;
extern const uint32_t g_ps2RecompiledFunctionTableEnd = 0x36b080;
extern const uint32_t g_ps2RecompiledFunctionTableSlotCount = (0x36b080-0x100000)/4;
PS2Runtime::RecompiledFunction g_ps2RecompiledFunctionTable[(0x36b080-0x100000)/4] = {};
void cvs2_register_closure(PS2Runtime &);
int install_native_bodies(PS2Runtime &);  // P85 native_bodies.cpp
void native_bodies_report();
namespace {
// CVS2_PROBE_PAD="flip:buttons:frames,..." (buttons hex, PS2 pressed bits as in
// scePadRead data[2] | data[3] << 8, e.g. 4000 = Cross): hold from that flFlip
// count for `frames` flips, then release. Uses PS2Recomp's existing test hook
// setPadOverrideState (active-low), no PS2Recomp change (s80r2).
// Optional 4th field `:port` (0/1) drives only that port through the per-port scePadRead wrapper below;
// without it an entry drives both ports, and a script with no port fields keeps the original single-state
// path. CVS2_PROBE_PAD=@file reads the script from a file (recordings are long).
struct PadPress { uint64_t flip, frames; uint16_t buttons; int port = -1; };
bool pad_per_port = false;
std::vector<PadPress> pad_script;
std::string png_out_path = "title_recomp.png";
uint64_t png_target_flip = 0;
std::vector<uint64_t> png_flip_list;  // P54: CVS2_PROBE_PNG_FLIP=a,b,c (any stage): <stem>_<flip>.png (+ RAM if RAMDUMP)
bool png_saved = false;
FILE *state_trace = nullptr;
uint64_t state_stop_flip = 0;
bool state_trace_complete = false;
EeScheduler *state_ee = nullptr;
uint64_t last_frame_hash = 0;
bool last_frame_valid = false;
std::string title_entry_path;
bool title_entry_captured = false;
PS2Runtime::RecompiledFunction guest_demo_wait00 = nullptr;
PS2Runtime::RecompiledFunction guest_draw_work_model_sub = nullptr;
PS2Runtime::RecompiledFunction guest_flExecuteClay = nullptr;
FILE *title_draw_trace = nullptr;
uint64_t title_draw_flip = 759;
uint32_t title_draw_work = 0;

uint32_t title_trace_u32(const uint8_t *ram, uint32_t addr) {
    if (addr > cvs2::recomp::ram_size - 4) throw std::runtime_error("title draw trace address outside RAM");
    uint32_t value;
    std::memcpy(&value, ram + addr, 4);
    return value;
}
float title_trace_f32(const uint8_t *ram, uint32_t addr) {
    const uint32_t bits = title_trace_u32(ram, addr);
    float value;
    std::memcpy(&value, &bits, 4);
    return value;
}
void title_trace_matrix(const uint8_t *ram, uint32_t addr, const char *name) {
    if (addr > cvs2::recomp::ram_size - 64) throw std::runtime_error("title draw matrix outside RAM");
    std::fprintf(title_draw_trace, " %s=", name);
    for (int i = 0; i < 16; ++i) {
        float value;
        std::memcpy(&value, ram + addr + i * 4, 4);
        std::fprintf(title_draw_trace, "%s%.9g", i ? "," : "", value);
    }
}
void title_trace_draw_work_model_sub(uint8_t *ram, R5900Context *ctx, PS2Runtime *rt) {
    const uint32_t saved = title_draw_work;
    title_draw_work = cvs2::recomp::word(*ctx, 4);
    if (title_draw_trace && cvs2::recomp::flip_count() == title_draw_flip) {
        const uint32_t w = title_draw_work;
        std::fprintf(title_draw_trace, "WORK flip=%llu ptr=%08x root=%d flags=%08x pos=%.9g,%.9g,%.9g\n",
                     static_cast<unsigned long long>(title_draw_flip), w,
                     static_cast<int16_t>(title_trace_u32(ram, w + 0x88)), title_trace_u32(ram, w + 0x28),
                     title_trace_f32(ram, w + 0x30),
                     title_trace_f32(ram, w + 0x34),
                     title_trace_f32(ram, w + 0x38));
        std::fflush(title_draw_trace);
    }
    guest_draw_work_model_sub(ram, ctx, rt);
    title_draw_work = saved;
}
void title_trace_flExecuteClay(uint8_t *ram, R5900Context *ctx, PS2Runtime *rt) {
    if (title_draw_trace && cvs2::recomp::flip_count() == title_draw_flip) {
        std::fprintf(title_draw_trace, "CLAY flip=%llu work=%08x handle=%08x state=%08x fade=%08x",
                     static_cast<unsigned long long>(title_draw_flip), title_draw_work,
                     cvs2::recomp::word(*ctx, 4), title_trace_u32(ram, 0x3F1F54),
                     title_trace_u32(ram, 0x3F1F3C));
        title_trace_matrix(ram, 0x4554B0, "world");
        title_trace_matrix(ram, 0x4554B0 + 33 * 64, "view");
        title_trace_matrix(ram, 0x4553F0, "viewproj");
        std::fputc('\n', title_draw_trace);
        std::fflush(title_draw_trace);
    }
    guest_flExecuteClay(ram, ctx, rt);
}

uint64_t hash_bytes(const uint8_t *data, size_t size) {
    uint64_t hash = 14695981039346656037ull;
    for (size_t i = 0; i < size; ++i) hash = (hash ^ data[i]) * 1099511628211ull;
    return hash;
}

// CVS2_PROBE_PAD=live: host keyboard/gamepad through shims/host_pad.c (SDL game controller API, one mapping
// on every OS; keyboard on pad 0) instead of a script. Window close or Escape stops the run. P38: per port.
// setPadOverrideState answers every port with one state (Pad.cpp readPadPortData), so live mode wraps the
// guest scePadRead 0x10DE30 (replaceFunction) and loads that call's port (a0) state into the override just
// before the library body runs. Port 0 = host pad 0, port 1 = host pad 1 (released when absent).
bool pad_live = false;
// CVS2_PROBE_PAD_RECORD=<file> (live mode): each run of held buttons is appended as flip:buttons:frames:port
// (the script syntax above) and flushed when it ends. Analog sticks are not recorded.
uint16_t live_pads_buttons(int i);
FILE *pad_rec = nullptr;
uint16_t rec_held[2] = {0, 0};
uint64_t rec_start[2] = {0, 0};
bool rec_first = true;
// P102: the whole session's pad input in the same script syntax, kept in memory for crash and freeze reports
// (a replay starts at boot, so a report needs every run since flip 0, not only the last minutes: a run costs
// about 20 bytes, an hour of play well under 1 MB). report_mu guards it and rec_held/rec_start, which the
// stall watchdog reads from its own thread.
std::mutex report_mu;
std::string session_pad;
bool session_first = true;
bool session_rec = false;  // the player always records; the probe only with CVS2_PROBE_REPORT in live mode
std::string pad_run(bool first, int port, uint64_t start, uint16_t held, uint64_t end) {
    char b[80];
    std::snprintf(b, sizeof b, "%s%llu:%x:%llu:%d", first ? "" : ",", (unsigned long long)start, held,
                  (unsigned long long)(end - start), port);
    return b;
}
void rec_emit(int port, uint64_t end) {
    if (!rec_held[port]) return;
    if (pad_rec) {
        std::fputs(pad_run(rec_first, port, rec_start[port], rec_held[port], end).c_str(), pad_rec);
        rec_first = false; std::fflush(pad_rec);
    }
    if (session_rec) { session_pad += pad_run(session_first, port, rec_start[port], rec_held[port], end); session_first = false; }
}
void rec_step(uint64_t n) {
    std::lock_guard<std::mutex> lock(report_mu);
    for (int i = 0; i < 2; ++i) {
        uint16_t h = static_cast<uint16_t>(~live_pads_buttons(i) & 0xFFFFu);
        if (h != rec_held[i]) { rec_emit(i, n); rec_held[i] = h; rec_start[i] = n; }
    }
}

// P102 crash and freeze reports. The player writes one to <save dir>/reports/<time>-<kind>/ on Unimplemented, a
// stall (no flFlip for CVS2_STALL_SECONDS, default 10), an unexpected scheduler stop, an exception or a host crash
// signal; the probe writes one to CVS2_PROBE_REPORT=<dir> on Unimplemented or its 3 s STALL. A report holds
// report.txt (failure, flip, EE threads pc/ra, build, ELF hash, replay command), pad.txt (session pad script),
// mc0/mc1 (the cards as they were at start), last_frame.png, settings and the end of game.log.
std::string report_root;   // empty: no reports
std::string report_cards;  // copy of mc0/mc1 taken at start
std::string report_save;   // player save dir (game.ini, game.log)
std::string report_elf_sha;
std::string force_spec;    // CVS2_FORCE_FAIL (test aid), repeated in the replay command
std::vector<uint8_t> last_png;
uint32_t last_png_w = 0, last_png_h = 0;
std::atomic<bool> report_done{false};
std::atomic<bool> run_returned{false};  // ee.run() is back: the freeze watchdog stops
std::string report_path;
uint8_t *report_ram = nullptr;
#ifndef CVS2_BUILD_REV
#define CVS2_BUILD_REV "unknown"
#endif

void report_copy_cards(const std::filesystem::path &from_root) {
    namespace fs = std::filesystem;
    std::error_code ec;
    fs::remove_all(report_cards, ec);
    fs::create_directories(report_cards, ec);
    for (const char *slot : {"mc0", "mc1"}) {
        const fs::path src = from_root / slot, dst = fs::path(report_cards) / slot;
        fs::create_directories(dst, ec);
        if (fs::exists(src)) fs::copy(src, dst, fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
        if (ec) std::cerr << "[report] card snapshot " << src.string() << ": " << ec.message() << std::endl;
    }
}

std::string write_report(const std::string &kind, const std::string &message, uint32_t address) {
    if (report_root.empty() || report_done.exchange(true)) return report_path;
    namespace fs = std::filesystem;
    std::error_code ec;
    std::cout.flush(); std::cerr.flush();
    char stamp[32];
    const std::time_t now = std::time(nullptr);
    std::strftime(stamp, sizeof stamp, "%Y%m%d-%H%M%S", std::localtime(&now));
    const fs::path dir = fs::path(report_root) / (std::string(stamp) + "-" + kind);
    fs::create_directories(dir, ec);
    const uint64_t flip = cvs2::recomp::flip_count();
    {
        std::lock_guard<std::mutex> lock(report_mu);
        std::string pad = session_pad;
        bool first = session_first;
        for (int i = 0; i < 2; ++i)  // runs still held at the failure end there (the recorder itself is untouched)
            if (rec_held[i] && flip > rec_start[i]) { pad += pad_run(first, i, rec_start[i], rec_held[i], flip); first = false; }
        if (FILE *f = std::fopen((dir / "pad.txt").string().c_str(), "w")) { std::fputs(pad.c_str(), f); std::fputc('\n', f); std::fclose(f); }
        if (!last_png.empty())
            stbi_write_png((dir / "last_frame.png").string().c_str(), int(last_png_w), int(last_png_h), 4,
                           last_png.data(), int(last_png_w) * 4);
    }
    for (const char *slot : {"mc0", "mc1"}) {
        fs::create_directories(dir / slot, ec);
        fs::copy(fs::path(report_cards) / slot, dir / slot, fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
    }
    if (!report_save.empty()) {
        fs::copy_file(fs::path(report_save) / "game.ini", dir / "game.ini", fs::copy_options::overwrite_existing, ec);
        std::ifstream log(fs::path(report_save) / "game.log", std::ios::binary);
        if (log) {  // the last 256 KiB
            log.seekg(0, std::ios::end); const std::streamoff size = log.tellg(), keep = std::min<std::streamoff>(size, 256 * 1024);
            log.seekg(size - keep); std::string tail(size_t(keep), '\0'); log.read(tail.data(), keep);
            std::ofstream(dir / "game.log.tail", std::ios::binary) << tail;
        }
    }
    FILE *f = std::fopen((dir / "report.txt").string().c_str(), "w");
    if (f) {
        std::fprintf(f, "format=cvs2-report-v1\nkind=%s\nmessage=%s\naddress=0x%08x\nflip=%llu\n", kind.c_str(),
                     message.c_str(), address, (unsigned long long)flip);
        if (state_ee) {
            const auto st = state_ee->snapshot();
            std::fprintf(f, "vsync_tick=%llu\nrunning_thread=%d\n", (unsigned long long)state_ee->currentVSyncTick(), st.runningThreadId);
            for (auto &t : st.threads)
                std::fprintf(f, "thread=%d pc=0x%08x ra=0x%08x status=%d wait=%d\n", t.id, t.pc, t.ra, int(t.status), int(t.waitReason));
        }
        if (report_ram) {  // guest state at the failure (the P68 state trace hashes); vsync_tick follows host pacing
            uint32_t sys = 0; std::memcpy(&sys, report_ram + 0x3F2570, 4);
            const bool ok = sys && sys <= cvs2::recomp::ram_size - 0x15A;
            std::fprintf(f, "sys_ptr=0x%08x\nsys_hash=%016llx\nplw0_hash=%016llx\nplw1_hash=%016llx\n", sys,
                         (unsigned long long)(ok ? hash_bytes(report_ram + sys, 0x15A) : 0),
                         (unsigned long long)hash_bytes(report_ram + 0x481780, 0x5D0),
                         (unsigned long long)hash_bytes(report_ram + 0x481780 + 0x5D0, 0x5D0));
        }
        std::fprintf(f, "build=%s %s\nelf_sha256=%s\nplayer=%s\nforce=%s\n", CVS2_BUILD_REV, __DATE__, report_elf_sha.c_str(),
                     game_mode ? "cvs2" : "probe", force_spec.c_str());
        std::fprintf(f, "pad=pad.txt (flip:buttons:frames:port runs since boot; analog sticks are not recorded)\n");
        std::fprintf(f, "replay=python3 tools/recomp_report_replay.py <this folder> (in the repository; copies it, runs the "
                        "O1 probe with pad.txt, mc0/mc1 and force, compares the failure)\n");
        std::fclose(f);
    }
    report_path = dir.string();
    std::cout << "[report] " << kind << " at flip " << flip << ": report written to " << report_path << std::endl;
    return report_path;
}

// P102 test aid: CVS2_FORCE_FAIL=unimplemented@ADDR[:N] or stall@ADDR[:N] fails at the Nth call (default 1) of the
// guest function ADDR, so the report and its replay can be checked. A stall waits until the report is written.
PS2Runtime::RecompiledFunction force_orig = nullptr;
uint32_t force_addr = 0;
unsigned force_left = 0;
bool force_stall = false;
std::atomic<bool> force_release{false};
void force_fail_body(uint8_t *ram, R5900Context *ctx, PS2Runtime *rt) {
    if (force_left && --force_left == 0) {
        std::cout << "[report] CVS2_FORCE_FAIL " << (force_stall ? "stall" : "unimplemented") << " at flip "
                  << cvs2::recomp::flip_count() << std::endl;
        if (!force_stall) throw cvs2::recomp::Unimplemented(force_addr, "forced by CVS2_FORCE_FAIL");
        while (!force_release) std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    force_orig(ram, ctx, rt);
}
void install_force_fail(PS2Runtime &rt) {
    const char *env = std::getenv("CVS2_FORCE_FAIL");
    if (!env || !*env) return;
    const std::string s(env);
    const size_t at = s.find('@');
    if (at == std::string::npos) throw std::runtime_error("CVS2_FORCE_FAIL: expected unimplemented@ADDR[:N] or stall@ADDR[:N]");
    const std::string what = s.substr(0, at);
    if (what != "unimplemented" && what != "stall") throw std::runtime_error("CVS2_FORCE_FAIL: unknown kind " + what);
    force_stall = what == "stall";
    char *end = nullptr;
    force_addr = uint32_t(std::strtoul(s.c_str() + at + 1, &end, 0));
    force_left = (end && *end == ':') ? unsigned(std::strtoul(end + 1, nullptr, 0)) : 1u;
    if (!force_left || !(force_orig = rt.lookupFunction(force_addr)) || !rt.replaceFunction(force_addr, force_fail_body))
        throw std::runtime_error("CVS2_FORCE_FAIL: no guest body at " + s.substr(at + 1));
    force_spec = s;
    std::cerr << "[report] CVS2_FORCE_FAIL=" << s << std::endl;
}

void crash_signal(int sig) {
    std::signal(sig, SIG_DFL);
    write_report("crash", std::string("host signal ") + std::to_string(sig), 0);  // best effort: not signal-safe
    std::raise(sig);
}
bool user_quit = false;  // live mode: Escape or window close
EeScheduler *live_ee = nullptr;
struct LivePad { uint16_t buttons = 0xFFFFu; unsigned char ax[4] = {0x80, 0x80, 0x80, 0x80}; };  // active-low; rx ry lx ly
LivePad live_pads[2];
uint16_t live_pads_buttons(int i) { return live_pads[i].buttons; }
PS2Runtime::RecompiledFunction guest_scePadRead = nullptr;

void live_scePadRead(uint8_t *ram, R5900Context *ctx, PS2Runtime *rt) {
    const unsigned port = cvs2::recomp::word(*ctx, 4);
    const LivePad &p = port < 2 ? live_pads[port] : LivePad{};
    ps2_stubs::setPadOverrideState(p.buttons, p.ax[2], p.ax[3], p.ax[0], p.ax[1]);
    guest_scePadRead(ram, ctx, rt);
}

void title_entry_demo_wait00(uint8_t *ram, R5900Context *ctx, PS2Runtime *rt) {
    // Capture before the first write in demo_wait00 (guest 0x2D64B0).
    if (!title_entry_captured) {
        constexpr uint32_t sys_pointer_addr = 0x3F2570;
        constexpr uint32_t psw_addr = 0x49D5D0;
        constexpr size_t sys_size = 0x204, psw_size = 0x50;
        uint32_t sys = 0;
        std::memcpy(&sys, ram + sys_pointer_addr, sizeof sys);
        if (!sys || sys > cvs2::recomp::ram_size - sys_size)
            throw std::runtime_error("P70 title entry has invalid Sys pointer");
        if (psw_addr > cvs2::recomp::ram_size - psw_size)
            throw std::runtime_error("P70 Psw address outside guest RAM");
        FILE *f = std::fopen(title_entry_path.c_str(), "wb");
        if (!f) throw std::runtime_error("P70 title entry capture not writable: " + title_entry_path);
        auto hex = [f](const uint8_t *p, size_t n) {
            for (size_t i = 0; i < n; ++i) std::fprintf(f, "%02x", p[i]);
            std::fputc('\n', f);
        };
        const uint64_t flip = cvs2::recomp::flip_count();
        std::fprintf(f, "format=p70-title-entry-v1\nflip=%llu\nsys_ptr=%08x\nsys_addr=%08x\nsys_size=%zu\npsw_addr=%08x\npsw_size=%zu\n",
                     static_cast<unsigned long long>(flip), sys, sys_pointer_addr, sys_size, psw_addr, psw_size);
        std::fprintf(f, "sys_hash=%016llx\npsw_hash=%016llx\n",
                     static_cast<unsigned long long>(hash_bytes(ram + sys, sys_size)),
                     static_cast<unsigned long long>(hash_bytes(ram + psw_addr, psw_size)));
        std::fputs("sys_hex=", f); hex(ram + sys, sys_size);
        std::fputs("psw_hex=", f); hex(ram + psw_addr, psw_size);
        // P65: both player works (player_work 0x481780, 2 x 0x5D0), appended so v1 readers stop after psw_hex.
        constexpr uint32_t plw_addr = 0x481780;
        constexpr size_t plw_size = 0xBA0;
        std::fprintf(f, "plw_addr=%08x\nplw_size=%zu\nplw_hash=%016llx\n", plw_addr, plw_size,
                     static_cast<unsigned long long>(hash_bytes(ram + plw_addr, plw_size)));
        if (std::fclose(f)) throw std::runtime_error("P70 title entry capture write failed");
        title_entry_captured = true;
        std::cout << "[probe] P70 title entry at flip " << flip << " Sys=0x" << std::hex << sys
                  << " Sys hash=" << hash_bytes(ram + sys, sys_size)
                  << " Psw hash=" << hash_bytes(ram + psw_addr, psw_size) << std::dec << std::endl;
    }
    guest_demo_wait00(ram, ctx, rt);
    if (title_entry_captured && state_ee && !std::getenv("CVS2_PROBE_TITLE_ENTRY_CONTINUE")) state_ee->requestStop();
}

void pad_on_flip(uint64_t n) {
    if (pad_live) {
        if (game_mode && n == 701) std::cout << "[game] title reached at flip 701" << std::endl;
        port_pad_poll();
        for (int i = 0; i < 2; ++i) {
            live_pads[i].buttons = static_cast<uint16_t>(~port_pad_buttons(i) & 0xFFFFu);
            port_pad_analog(i, live_pads[i].ax);
        }
        // P102 test aid: CVS2_GAME_TEST_PAD=@file adds a pad script to the live input (both are recorded).
        for (auto &p : pad_script)
            if (n >= p.flip && n < p.flip + p.frames)
                for (int i = 0; i < 2; ++i) if (p.port < 0 || p.port == i) live_pads[i].buttons &= static_cast<uint16_t>(~p.buttons);
        ps2_stubs::setPadOverrideState(live_pads[0].buttons, live_pads[0].ax[2], live_pads[0].ax[3], live_pads[0].ax[0], live_pads[0].ax[1]);
        if (pad_rec || session_rec) rec_step(n);
        if (live_ee && port_pad_quit_requested()) { user_quit = true; live_ee->requestStop(); }
        return;
    }
    if (pad_per_port) {
        uint16_t h[2] = {0, 0};
        for (auto &p : pad_script) if (n >= p.flip && n < p.flip + p.frames) for (int i = 0; i < 2; ++i) if (p.port < 0 || p.port == i) h[i] |= p.buttons;
        for (int i = 0; i < 2; ++i) live_pads[i].buttons = static_cast<uint16_t>(~h[i]);
        ps2_stubs::setPadOverrideState(live_pads[0].buttons, 0x80, 0x80, 0x80, 0x80);
        return;
    }
    uint16_t held = 0;
    for (auto &p : pad_script) if (n >= p.flip && n < p.flip + p.frames) held |= p.buttons;
    ps2_stubs::setPadOverrideState(static_cast<uint16_t>(~held), 0x80, 0x80, 0x80, 0x80);
}

// Field weave (our code; the PS2Recomp library is never edited). CvS2 renders one 224-line field per
// frame with a half-line offset on alternate fields; a TV or PCSX2 shows both fields interleaved at 448
// lines. We keep the latest field of each parity and interleave them. The parity of a new field is the
// opposite of the previous one unless the image clearly says otherwise (its lines fit between the other
// field's lines the other way round). CVS2_WEAVE=0 disables (one field, 224 lines, as before).
struct FieldWeave {
    std::vector<uint8_t> field[2];
    uint32_t w = 0, h = 0;
    int last = -1;
} g_weave;

uint64_t weave_cost(const std::vector<uint8_t> &cur, const std::vector<uint8_t> &other, uint32_t w, uint32_t h, int parity) {
    uint64_t cost = 0;
    for (uint32_t k = 1; k + 1 < h; k += 2)
        for (uint32_t x = 0; x < w; x += 4) {
            const size_t i = (size_t(k) * w + x) * 4 + 1;  // green channel
            const int a = other[i], b = parity ? other[i + size_t(w) * 4] : other[i - size_t(w) * 4];
            cost += uint64_t(std::abs(int(cur[i]) * 2 - a - b));
        }
    return cost;
}

void weave_fields(std::vector<uint8_t> &px, uint32_t w, uint32_t &h) {
    static const bool enabled = [] { const char *e = std::getenv("CVS2_WEAVE"); return !(e && e[0] == '0'); }();
    FieldWeave &s = g_weave;
    if (!enabled || h == 0 || h > 256 || px.size() < size_t(w) * h * 4) { s = FieldWeave{}; return; }
    if (s.w != w || s.h != h) { s = FieldWeave{}; s.w = w; s.h = h; }
    int parity = -1;
    for (int p = 0; p < 2; ++p)
        if (s.field[p].size() == px.size() && std::memcmp(s.field[p].data(), px.data(), px.size()) == 0) parity = p;  // same field again
    if (parity < 0) {
        parity = s.last < 0 ? 0 : (s.last ^ 1);
        const std::vector<uint8_t> &other = s.field[parity ^ 1];
        if (!other.empty()) {
            const uint64_t keep = weave_cost(px, other, w, h, parity), flip = weave_cost(px, other, w, h, parity ^ 1);
            if (flip * 10 < keep * 7) parity ^= 1;  // strong evidence only, so flat images keep alternating
        }
        s.field[parity] = px;
        s.last = parity;
    }
    const std::vector<uint8_t> &cur = s.field[parity];
    const std::vector<uint8_t> &other = s.field[parity ^ 1].empty() ? cur : s.field[parity ^ 1];
    const size_t row = size_t(w) * 4;
    std::vector<uint8_t> out(row * h * 2);
    // P58: motion-adaptive. Where a pixel of the older field lies outside the range of the newer field's
    // lines above and below it (by more than kSlack on any colour channel), it is motion: show the newer
    // field's interpolation there instead, so moving objects do not comb at any flip rate. Still areas keep
    // the full weave. CVS2_DEINT=0 keeps the plain weave.
    static const bool adaptive = [] { const char *e = std::getenv("CVS2_DEINT"); return !(e && e[0] == '0'); }();
    constexpr int kSlack = 24;
    for (uint32_t k = 0; k < h; ++k) {
        std::memcpy(out.data() + (2 * k + parity) * row, cur.data() + k * row, row);
        uint8_t *dst = out.data() + (2 * k + (parity ^ 1)) * row;
        const uint8_t *o = other.data() + k * row;
        if (!adaptive || &other == &cur) { std::memcpy(dst, o, row); continue; }
        // newer-field lines around output line 2k+(parity^1): parity 0 -> k, k+1; parity 1 -> k-1, k
        const uint32_t ka = parity ? (k ? k - 1 : 0) : k, kb = parity ? k : std::min(k + 1, h - 1);
        const uint8_t *a = cur.data() + ka * row, *b = cur.data() + kb * row;
        for (uint32_t x = 0; x < w * 4; x += 4) {
            bool motion = false;
            for (int c = 0; c < 3; ++c) {
                const int lo = std::min(a[x + c], b[x + c]) - kSlack, hi = std::max(a[x + c], b[x + c]) + kSlack;
                if (o[x + c] < lo || o[x + c] > hi) motion = true;
            }
            if (motion)
                for (int c = 0; c < 4; ++c) dst[x + c] = uint8_t((a[x + c] + b[x + c] + 1) >> 1);
            else
                std::memcpy(dst + x, o + x, 4);
        }
    }
    px.swap(out);
    h *= 2;
}

void render_on_flip(uint64_t n, PS2Runtime *rt) {
    if (!rt) return;
    last_frame_valid = false;
    static const bool framelog = std::getenv("CVS2_PROBE_FRAMELOG") != nullptr;  // P33 evidence: per-flip size/hash
    rt->gs().latchHostPresentationFrame();
    std::vector<uint8_t> pixels;
    uint32_t w = 0, h = 0, dispFbp = 0, srcFbp = 0;
    bool usedPref = false;
    if (rt->gs().copyLatchedHostPresentationFrame(pixels, w, h, &dispFbp, &srcFbp, &usedPref) && !pixels.empty() && w > 0 && h > 0) {
        weave_fields(pixels, w, h);
        if (state_trace) { last_frame_hash = hash_bytes(pixels.data(), pixels.size()); last_frame_valid = true; }
        if (framelog) {
            uint64_t hash = 1469598103934665603ull;
            size_t lit = 0, top = 0;
            const uint32_t *q = reinterpret_cast<const uint32_t *>(pixels.data());
            for (size_t i = 0; i < size_t(w) * h; ++i) {
                hash = (hash ^ q[i]) * 1099511628211ull;
                if (q[i] & 0x00FFFFFFu) { ++lit; if (i < size_t(w) * (h / 2)) ++top; }
            }
            std::cout << "[frame] flip=" << n << " " << w << "x" << h << " hash=" << std::hex << hash << std::dec
                      << " lit=" << lit << " lit_top_half=" << top << " dispFbp=0x" << std::hex << dispFbp
                      << " srcFbp=0x" << srcFbp << std::dec << " preferred=" << usedPref << " ctx0fbp=0x" << std::hex << rt->gs().getContextFrame(0).fbp
                      << " ctx1fbp=0x" << rt->gs().getContextFrame(1).fbp << std::dec << std::endl;
        }
        if (framelog) {  // P33: raw VRAM occupancy of the displayed buffer (swizzled, so a count only)
            rt->gs().refreshDisplaySnapshot();
            uint32_t sz = 0;
            const uint8_t *vram = rt->gs().lockDisplaySnapshot(sz);
            size_t nz = 0;
            const size_t span = size_t(w) * h * 4u;
            if (vram && sz >= dispFbp * 8192u + span) {
                const uint32_t *v = reinterpret_cast<const uint32_t *>(vram + dispFbp * 8192u);
                for (size_t i = 0; i < span / 4; ++i) nz += (v[i] & 0xFFFFFFu) != 0;
            }
            rt->gs().unlockDisplaySnapshot();
            std::cout << "[vram] flip=" << n << " display_fbp=0x" << std::hex << dispFbp << std::dec << " nonzero=" << nz << std::endl;
        }
        {   // P143: CVS2_GS_GPU=on presents the GPU frame (render scale N) woven with the parity chosen above
            static const bool weave = [] { const char *e = std::getenv("CVS2_WEAVE"); return !(e && e[0] == '0'); }();
            static const bool adaptive = [] { const char *e = std::getenv("CVS2_DEINT"); return !(e && e[0] == '0'); }();
            // Without CPU drawing the VRAM frame is empty, so the parity is the vsync-tick parity the CPU weave
            // matches on every fight flip (P58).
            const int parity = !cvs2::recomp::gs_gpu_cpu_draws() && state_ee ? int(state_ee->currentVSyncTick() & 1u)
                                                                             : (g_weave.last < 0 ? 0 : g_weave.last);
            if (!cvs2::recomp::gs_gpu_present(srcFbp, parity, !weave ? 2 : adaptive ? 1 : 0))
                port_gfx_present_frame(reinterpret_cast<const uint32_t *>(pixels.data()), int(w), int(h));  // P42: own size, 4:3
        }
        if (!report_root.empty()) {  // P102: the last presented frame goes into a report (a swap, no copy)
            std::lock_guard<std::mutex> lock(report_mu);
            if (game_mode) { last_png.swap(pixels); last_png_w = w; last_png_h = h; }
            else { last_png = pixels; last_png_w = w; last_png_h = h; }
        }
        if (game_mode) return;  // P99: the player only presents; PNG/RAW/scene captures are probe tools
        bool should_save = false;
        // P04: state-synced captures. CVS2_PROBE_PNG_AFTER="a,b,c:k1,k2,..." saves <png stem>_k<k>.png at the k-th flip
        // after Sys[1..3] (Sys = *(u32 *)0x3F2570) first equals a,b,c (k = 0: that flip). PCSX2 is synced the same
        // way with a conditional breakpoint on flFlip (tools/pcsx2_frames.py), so both sides show the same game state.
        static const char *after_env = std::getenv("CVS2_PROBE_PNG_AFTER");
        if (after_env) {
            static int want[3] = {-1, -1, -1};
            static std::vector<uint64_t> ks;
            static bool parsed = false;
            static int64_t since = -1;
            if (!parsed) {
                parsed = true;
                std::sscanf(after_env, "%d,%d,%d", &want[0], &want[1], &want[2]);
                if (const char *c = std::strchr(after_env, ':'))
                    for (const char *q = c + 1; *q; ) { char *e; ks.push_back(std::strtoull(q, &e, 0)); q = *e ? e + 1 : e; }
            }
            const uint8_t *r = rt->memory().getRDRAM();
            uint32_t sys = 0; std::memcpy(&sys, r + 0x3F2570, 4);
            if (since < 0 && sys && sys < 0x1FFFFF0u && r[sys + 1] == want[0] && r[sys + 2] == want[1] && r[sys + 3] == want[2]) {
                since = 0;
                std::cout << "[probe] PNG_AFTER: Sys " << want[0] << ',' << want[1] << ',' << want[2] << " at flip " << n << std::endl;
            } else if (since >= 0) ++since;
            for (uint64_t k : ks) if (since >= 0 && uint64_t(since) == k) {
                std::string png = png_out_path; size_t dot = png.rfind('.');
                png = (dot == std::string::npos ? png : png.substr(0, dot)) + "_k" + std::to_string(k) + ".png";
                if (stbi_write_png(png.c_str(), int(w), int(h), 4, pixels.data(), int(w) * 4))
                    std::cout << "[probe] Saved frame " << n << " (k=" << k << ") to " << png << std::endl;
            }
        }
        // P44: scene gate. CVS2_PROBE_SCENE=<settle flips> saves the PNG (and the RAM/VU1 dump when
        // CVS2_PROBE_RAMDUMP=<prefix> is set) once the stage layer (Work_chain_top 0x485370 layer 7,
        // next ptr +0xC, handler +0x10 == 0x2D5A00) holds >= 50 nodes for that many consecutive flips.
        // Flip numbers differ between replay runs, guest state does not.
        static const char *scene_env = std::getenv("CVS2_PROBE_SCENE");
        if (scene_env && !png_saved) {
            static uint64_t settle = std::strtoull(scene_env, nullptr, 0), run = 0;
            const uint8_t *r = rt->memory().getRDRAM();
            auto rd = [&](uint32_t a) { uint32_t v = 0; if (a < 0x1FFFFF0u) std::memcpy(&v, r + a, 4); return v; };
            uint32_t node = rd(0x485370 + 4 * 7); int cnt = 0; bool handler_ok = true;
            for (; node && node < 0x2000000u && cnt < 300; node = rd(node + 0xC), ++cnt)
                if (rd(node + 0x10) != 0x2D5A00u) handler_ok = false;
            { static int last[16] = {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}; bool chg = false; int c2[16];
              for (int l = 0; l < 16; ++l) { int c = 0; for (uint32_t nd = rd(0x485370 + 4 * l); nd && nd < 0x2000000u && c < 300; nd = rd(nd + 0xC)) ++c; c2[l] = c; if (c != last[l]) chg = true; }
              if (chg) { std::cout << "[probe] layers flip=" << n << ":"; for (int l = 0; l < 16; ++l) { std::cout << ' ' << c2[l]; last[l] = c2[l]; } std::cout << std::endl; } }
            if (cnt >= 50 && handler_ok) ++run; else run = 0;
            // Series: CVS2_PROBE_SCENE_EVERY=<flips> (default 0 = single shot) saves up to 8 frames, each with its own
            // PNG/dump named <png stem>_<flip>, so a settled fight frame can be chosen after the round-intro wipe.
            static const uint64_t every = std::getenv("CVS2_PROBE_SCENE_EVERY") ? std::strtoull(std::getenv("CVS2_PROBE_SCENE_EVERY"), nullptr, 0) : 0;
            static int series_saved = 0;
            bool hit = run > settle && (every == 0 || ((run - settle - 1) % every == 0));
            if (hit) {
                std::cout << "[probe] scene gate hit at flip " << n << " (layer7 nodes " << cnt << ")" << std::endl;
                std::string stem = every ? std::to_string(n) : std::string();
                if (every) {
                    std::string png = png_out_path; size_t dot = png.rfind('.');
                    png = (dot == std::string::npos ? png : png.substr(0, dot)) + "_" + stem + ".png";
                    if (stbi_write_png(png.c_str(), int(w), int(h), 4, pixels.data(), int(w) * 4)) std::cout << "[probe] Saved frame " << n << " to " << png << std::endl;
                } else should_save = true;
                if (const char *pre = std::getenv("CVS2_PROBE_RAMDUMP")) {
                    std::string base(pre); if (every) base += "_" + stem;
                    if (FILE *f = std::fopen((base + ".ram").c_str(), "wb")) { std::fwrite(r, 1, 32u << 20, f); std::fclose(f); }
                    rt->gs().refreshDisplaySnapshot();  // P47: raw 4 MiB VRAM next to the RAM dump
                    { uint32_t vsz = 0; const uint8_t *vv = rt->gs().lockDisplaySnapshot(vsz);
                      if (vv && vsz) if (FILE *f = std::fopen((base + ".vram").c_str(), "wb")) { std::fwrite(vv, 1, vsz, f); std::fclose(f); }
                      rt->gs().unlockDisplaySnapshot(); }
                    if (FILE *f = std::fopen((base + ".vu1code").c_str(), "wb")) { std::fwrite(rt->memory().getVU1Code(), 1, 16384, f); std::fclose(f); }
                    if (FILE *f = std::fopen((base + ".vu1data").c_str(), "wb")) { std::fwrite(rt->memory().getVU1Data(), 1, 16384, f); std::fclose(f); }
                }
                if (every && ++series_saved >= 8) png_saved = true;
            }
        } else if (!png_flip_list.empty()) {
            for (uint64_t f : png_flip_list) if (f == n) {
                std::string png = png_out_path; size_t dot = png.rfind('.');
                png = (dot == std::string::npos ? png : png.substr(0, dot)) + "_" + std::to_string(n) + ".png";
                if (stbi_write_png(png.c_str(), int(w), int(h), 4, pixels.data(), int(w) * 4)) std::cout << "[probe] Saved frame " << n << " to " << png << std::endl;
                if (std::getenv("CVS2_PROBE_RAW")) {
                    std::string raw = png.substr(0, png.size() - 4) + ".rgba";
                    FILE *out = std::fopen(raw.c_str(), "wb");
                    if (!out || std::fwrite(pixels.data(), 1, pixels.size(), out) != pixels.size() || std::fclose(out))
                        throw std::runtime_error("recomp raw frame write failed: " + raw);
                }
                if (const char *pre = std::getenv("CVS2_PROBE_RAMDUMP"))
                    if (FILE *f2 = std::fopen((std::string(pre) + "_" + std::to_string(n) + ".ram").c_str(), "wb")) { std::fwrite(rt->memory().getRDRAM(), 1, 32u << 20, f2); std::fclose(f2); }
            }
        } else if (png_target_flip > 0) {
            if (n >= png_target_flip && !png_saved) should_save = true;
        } else {
            // Auto-detect title screen: non-black frame after flip 150
            if (n >= 150 && !png_saved) {
                // Check if frame has non-zero pixels
                const uint32_t *p = reinterpret_cast<const uint32_t *>(pixels.data());
                size_t non_zero = 0;
                for (size_t i = 0; i < pixels.size() / 4; ++i) {
                    if (p[i] & 0x00FFFFFFu) { non_zero++; if (non_zero > 100) break; }
                }
                if (non_zero > 100) should_save = true;
            }
        }
        if (should_save) {
            if (stbi_write_png(png_out_path.c_str(), int(w), int(h), 4, pixels.data(), int(w) * 4)) {
                std::cout << "[probe] Saved frame " << n << " (" << w << "x" << h << ") to " << png_out_path << std::endl;
                png_saved = true;
            }
        }
    }
}
// P89 test aid (our code): CVS2_TEST_ONE_HP=p1|p2|both keeps that side's vital (PLW +0x144, s16) at 1 so any hit
// KOs, and CVS2_TEST_FULL_HP=p1|p2|both refills it to max (+0x148). player_work 0x481780 holds two 0x5D0-byte slots
// (slot 0 = P1 side, slot 1 = P2 side; config/symbol_addrs.txt). It acts only while Sys[0] == 2 (fight scene, P87
// traces) and only on a live vital (>= 0), so a KO (vital < 0, calc_main) is never undone. Changes the guest: off by
// default and never on in determinism runs.
int test_hp_mask(const char *name) {
    const char *e = std::getenv(name);
    if (!e || !*e) return 0;
    const std::string v(e);
    if (v == "p1") return 1;
    if (v == "p2" || v == "1") return 2;
    if (v == "both") return 3;
    if (v == "off" || v == "0") return 0;
    throw std::runtime_error(std::string(name) + " must be p1, p2, both or off");
}
void test_hp_on_flip(uint64_t n, uint8_t *ram) {
    static const int one = test_hp_mask("CVS2_TEST_ONE_HP"), full = test_hp_mask("CVS2_TEST_FULL_HP");
    static bool logged = false;
    static bool down[2] = {false, false};
    if (!(one | full)) return;
    if (!logged) { std::fprintf(stderr, "[test] one-hp mask %d, full-hp mask %d (P89 test aid)\n", one, full); logged = true; }
    uint32_t sys = 0;
    std::memcpy(&sys, ram + 0x3F2570, 4);
    if (!sys || sys >= cvs2::recomp::ram_size || ram[sys] != 2) return;
    for (int slot = 0; slot < 2; ++slot) {
        uint8_t *w = ram + 0x481780 + 0x5D0 * slot;
        int16_t vit, max;
        std::memcpy(&vit, w + 0x144, 2);
        std::memcpy(&max, w + 0x148, 2);
        if (vit < 0 && max > 0 && !down[slot]) std::fprintf(stderr, "[test] flip %llu P%d vital < 0 (KO)\n", static_cast<unsigned long long>(n), slot + 1);
        down[slot] = vit < 0;
        if (vit < 0 || max <= 0) continue;
        int16_t want = vit;
        if (one & (1 << slot)) want = vit > 1 ? 1 : vit;
        else if ((full & (1 << slot)) && vit < max) want = max;
        if (want != vit) std::memcpy(w + 0x144, &want, 2);
    }
}
// P140: port credit as the first entry of the ending staff roll. staff_roll00 0x2D2EA0 sets staff_ptr 0x3F25FC to
// staff_tbl 0x398B90 (0x834 bytes, a byte script); staff_roll01 0x2D3040 emits one line every wait_time_tbl 0x398B60
// ticks through staff_name_set 0x2D39A0 (src/staff.c). Script codes: < 0x80 glyph (0x00-0x19 A-Z, 0x48 &, 0x7F space),
// 0x8n colour n, 0x9n size n, 0xA0+n centre n glyphs, 0xF1 start the end models, 0xFE end of line, 0xFF end of roll.
// We wrap staff_roll01 (replaceFunction; it is reached through staff_roll_jmp__38 0x3998F0): while staff_ptr still
// points at the table start (the roll was just set up), we copy our lines plus the game's own table (read from guest
// RAM at run time, never committed) into an unused kernel-area window and point staff_ptr there, so the roll grows
// by our entry and the game's entries follow unchanged. CVS2_STAFF_CREDIT=0 turns it off (port/recomp/README.md).
namespace {
constexpr uint32_t kStaffPtr = 0x3F25FC, kStaffTbl = 0x398B90, kStaffTblSize = 0x834;
constexpr uint32_t kStaffCopy = 0x000C0000;  // EE kernel area: below the ELF (0x100000), above the runtime's syscall mirror (0x80000)
std::vector<uint8_t> staff_credit_lines() {
    auto line = [](std::vector<uint8_t> &o, std::initializer_list<uint8_t> codes, const char *text) {
        o.insert(o.end(), codes);
        o.push_back(uint8_t(0xA0 + std::strlen(text)));
        for (const char *c = text; *c; ++c)
            o.push_back(*c == ' ' ? 0x7F : *c == '&' ? 0x48 : uint8_t(*c - 'A'));
        o.push_back(0xFE);
    };
    std::vector<uint8_t> o{0xFE};                   // the opening blank line, as the game's own table starts
    line(o, {0x91, 0x82}, "DECOMP & PORT");         // size 1, colour 2: the game's section heading style
    o.push_back(0xFE);
    line(o, {0x90}, "MR BRAINZ");                   // size 0, colour 0: the game's name style
    line(o, {}, "LLM VIBES");
    o.insert(o.end(), {0xFE, 0xFE});                // with the table's own opening blank: 3 blanks between sections
    return o;
}
}  // namespace
PS2Runtime::RecompiledFunction guest_staff_roll01 = nullptr;
void staff_credit_insert(uint8_t *ram) {
    const unsigned long long n = cvs2::recomp::flip_count();
    uint32_t ptr = 0;
    std::memcpy(&ptr, ram + kStaffPtr, 4);
    if (ptr != kStaffTbl) return;
    const uint8_t *tbl = ram + kStaffTbl;
    const uint8_t *end = static_cast<const uint8_t *>(std::memchr(tbl, 0xFF, kStaffTblSize));
    if (!end || tbl[0] != 0xFE) {
        std::fprintf(stderr, "[staff] flip %llu: staff_tbl does not look like the roll script; credit not added\n", n);
        return;
    }
    std::vector<uint8_t> roll = staff_credit_lines();
    roll.insert(roll.end(), tbl, end + 1);
    // The window must hold zeros or our own earlier copy (a second arcade clear in the same run).
    static std::vector<uint8_t> written;
    uint8_t *dst = ram + kStaffCopy;
    for (size_t i = 0; i < roll.size(); ++i)
        if (dst[i] != (i < written.size() ? written[i] : 0)) {
            std::fprintf(stderr, "[staff] flip %llu: window 0x%X not free; credit not added\n", n, kStaffCopy);
            return;
        }
    std::memcpy(dst, roll.data(), roll.size());
    written = roll;
    const uint32_t to = kStaffCopy;
    std::memcpy(ram + kStaffPtr, &to, 4);
    std::fprintf(stderr, "[staff] flip %llu: staff roll starts; credit added (%zu + %zu bytes at 0x%X)\n", n,
                 roll.size() - size_t(end + 1 - tbl), size_t(end + 1 - tbl), kStaffCopy);
}
void staff_roll01_credit(uint8_t *ram, R5900Context *ctx, PS2Runtime *rt) {
    staff_credit_insert(ram);
    guest_staff_roll01(ram, ctx, rt);
}
void install_staff_credit(PS2Runtime &rt) {
    const char *e = std::getenv("CVS2_STAFF_CREDIT");
    if (e && e[0] == '0') return;
    constexpr uint32_t kStaffRoll01 = 0x2D3040;
    if (!rt.hasFunction(kStaffRoll01) || !(guest_staff_roll01 = rt.lookupFunction(kStaffRoll01)) ||
        !rt.replaceFunction(kStaffRoll01, staff_roll01_credit))
        std::fprintf(stderr, "[staff] staff_roll01 0x2D3040 not bound: no port credit in the staff roll\n");
}
// P101: CVS2_SND_CAPTURE=<file> with PORT_HEADLESS=1 (no audio device pulls the mixer) renders the mixer once per
// flip into <file> as raw 48 kHz stereo s16le, 59.94 flips/s (800.8 frames a flip, rounded per flip so the total
// stays exact). Deterministic: same pad, same samples. With a device open the device owns the mixer: no capture.
void snd_capture_on_flip(uint64_t n) {
    static FILE *f = [] {
        const char *path = std::getenv("CVS2_SND_CAPTURE"), *h = std::getenv("PORT_HEADLESS");
        if (!path || !*path) return static_cast<FILE *>(nullptr);
        if (!h || *h != '1') { std::fprintf(stderr, "[snd] CVS2_SND_CAPTURE needs PORT_HEADLESS=1; no capture\n"); return static_cast<FILE *>(nullptr); }
        FILE *out = std::fopen(path, "wb");
        if (!out) std::fprintf(stderr, "[snd] cannot write %s\n", path);
        else std::fprintf(stderr, "[snd] capture to %s (raw 48 kHz stereo s16le, one block a flip)\n", path);
        return out;
    }();
    if (!f) return;
    static std::vector<int16_t> buf;
    const uint64_t from = n * 48000ull * 1001ull / 60000ull, to = (n + 1) * 48000ull * 1001ull / 60000ull;
    const int frames = static_cast<int>(to - from);
    buf.resize(static_cast<size_t>(frames) * 2);
    port_snd_render(buf.data(), frames);
    std::fwrite(buf.data(), sizeof(int16_t), buf.size(), f);
    std::fflush(f);
}
void trace_on_flip(uint64_t n, PS2Runtime *rt) {
    render_on_flip(n, rt);
    if (rt) test_hp_on_flip(n, rt->memory().getRDRAM());
    snd_capture_on_flip(n);
    if (!state_trace || !rt) return;
    const uint8_t *ram = rt->memory().getRDRAM();
    uint32_t sys = 0;
    std::memcpy(&sys, ram + 0x3F2570, sizeof sys);
    const bool valid_sys = sys != 0 && sys <= cvs2::recomp::ram_size - 0x15Au;
    const uint32_t mode = valid_sys ? uint32_t(ram[sys]) | (uint32_t(ram[sys + 1]) << 8) |
                                      (uint32_t(ram[sys + 2]) << 16) | (uint32_t(ram[sys + 3]) << 24) : 0;
    const uint64_t sys_hash = valid_sys ? hash_bytes(ram + sys, 0x15A) : 0;
    const uint64_t p0_hash = hash_bytes(ram + 0x481780, 0x5D0);
    const uint64_t p1_hash = hash_bytes(ram + 0x481780 + 0x5D0, 0x5D0);
    auto rd32 = [&](uint32_t a) { uint32_t v = 0; if (a <= cvs2::recomp::ram_size - 4) std::memcpy(&v, ram + a, 4); return v; };
    uint32_t node = rd32(0x485370 + 4 * 7);
    unsigned fight_nodes = 0;
    bool fight_handlers = true;
    while (node && node <= cvs2::recomp::ram_size - 0x14 && fight_nodes < 300) {
        if (rd32(node + 0x10) != 0x2D5A00u) fight_handlers = false;
        ++fight_nodes;
        node = rd32(node + 0xC);
    }
    if (!fight_handlers) fight_nodes = 0;
    std::fprintf(state_trace, "%llu,%08x,%08x,%u,%016llx,%016llx,%016llx,",
                 static_cast<unsigned long long>(n), sys, mode, fight_nodes,
                 static_cast<unsigned long long>(sys_hash), static_cast<unsigned long long>(p0_hash),
                 static_cast<unsigned long long>(p1_hash));
    if (last_frame_valid) std::fprintf(state_trace, "%016llx\n", static_cast<unsigned long long>(last_frame_hash));
    else std::fputs("-\n", state_trace);
    if (n % 60 == 0) std::fflush(state_trace);
    if (state_stop_flip && n >= state_stop_flip && state_ee) {
        state_trace_complete = true;
        state_ee->requestStop();
    }
}
void parse_pad_script(const char *env) {
    std::string s(env);
    if (!s.empty() && s[0] == '@') {
        FILE *f = std::fopen(s.c_str() + 1, "rb");
        if (!f) throw std::runtime_error("CVS2_PROBE_PAD file not readable: " + s.substr(1));
        s.clear(); char buf[4096]; size_t k;
        while ((k = std::fread(buf, 1, sizeof buf, f)) > 0) s.append(buf, k);
        std::fclose(f);
        for (char &ch : s) if (ch == '\n' || ch == '\r' || ch == ' ') ch = ',';
    }
    for (size_t at = 0; at < s.size();) {
        size_t end = s.find(',', at); if (end == std::string::npos) end = s.size();
        unsigned b = 0; unsigned long long f = 0, d = 1; int port = -1;
        if (std::sscanf(s.substr(at, end - at).c_str(), "%llu:%x:%llu:%d", &f, &b, &d, &port) >= 2) {
            pad_script.push_back({f, d, static_cast<uint16_t>(b), port});
            if (port >= 0) pad_per_port = true;
        }
        at = end + 1;
    }
}
void check(bool ok) { if (!ok) throw std::runtime_error("ABI check failed"); }
void callback_test(uint8_t *ram, R5900Context *c, PS2Runtime *) {
    *cvs2::recomp::span(ram, 0x100, 1) = static_cast<uint8_t>(cvs2::recomp::word(*c, 4));
    cvs2::recomp::result(*c, 99);
}
void abi_test(PS2Runtime &rt, uint8_t *ram) {
    using namespace cvs2::recomp;
    R5900Context c{};
    uint32_t ra = 0x145118;
    std::memcpy(&c.r[31], &ra, 4);
    result(c, 0xffffffff);
    int64_t scalar;
    std::memcpy(&scalar, &c.r[2], 8);
    check(scalar == -1 && c.pc == ra);
    check(span(ram, 0x80000100, 4) == ram+0x100);
    check(span(ram, 0xa0000100, 4) == ram+0x100);
    for (uint32_t a : {0u, 0x10000000u, 0x1ffffffu, 0xfffffffcu}) {
        bool rejected = false;
        try { span(ram, a, 8); } catch (const std::out_of_range &) { rejected = true; }
        check(rejected);
    }
    rt.replaceFunction(0x100000, callback_test);
    auto before = c;
    uint32_t arg = 42;
    callback(ram, c, rt, 0x100000, &arg, 1);
    check(ram[0x100] == 42 && std::memcmp(&before, &c, sizeof c) == 0);
    install(rt);
    auto invoke = [&](uint32_t address) { rt.lookupFunction(address)(ram, &c, &rt); };
    uint32_t dest=0x200, source=0x100, count=1;
    std::memcpy(&c.r[4], &dest, 4); std::memcpy(&c.r[5], &source, 4);
    std::memcpy(&c.r[6], &count, 4);
    invoke(0x124300);
    check(ram[dest] == 42 && word(c, 2) == dest);
    c.f[12] = 9;
    invoke(0x125cc0);  // flSqrt thunk (flPow runs as guest code since P07)
    check(c.f[0] == 3 && c.pc == ra);
    bool blocked = false;
    try { invoke(0x134d00); } catch (const Unimplemented &e) {
        blocked = e.address == 0x106648;
    }
    check(blocked);
    auto load = [&](uint32_t a) { uint32_t v; std::memcpy(&v,span(ram,a,4),4); return v; };
    const uint32_t fms_expected[]={guest_heap,guest_heap,0x1f00000,guest_heap,0x1200000,64};
    for (unsigned i=0;i<6;++i) check(load(0x45f1f0+4*i)==fms_expected[i]);
    const uint32_t mgr_expected[]={0x3000,0xcfa000,0x51a8e0,1,0x1306000,0x1206000,16,0x100000};
    for (unsigned i=0;i<8;++i) check(load(0x54a8e0+4*i)==mgr_expected[i]);
    for (unsigned i=0;i<2;++i) {
        check(load(0x51a8e0+16*i+4)==0x80000);
        check(load(0x51a8e0+16*i+8)==16 && load(0x51a8e0+16*i+12)==0);
    }
    check(load(0x51a900)==0 && load(0x45f1a8)==0);
    bool bad_frame=false;
    try { guest_frame(ram,ram_size-4); } catch (const std::out_of_range &) { bad_frame=true; }
    check(bad_frame);
    check(load(0x45f1b8)==1 && load(0x45f1bc)==2);
    check(load(0x51a8e0)==0x1206000 && load(0x51a8f0)==0x1286000);
    check(load(0x45f1ac)==0x1206000 && load(0x45f1b0)==0x1286000);
    check(load(0x3f1f84)==0x124340 && load(0x3f1f80)==0x1183f8);
    check(load(0x3f1f60)==224 && load(0x3f1f64)==640);
    uint32_t frame=0x300;
    std::memcpy(&c.r[4],&frame,4); invoke(0x124360);
    check(word(c,2)==1 && load(frame)==guest_heap && load(frame+4)==0);
    uint32_t bytes=65; std::memcpy(&c.r[4],&bytes,4); invoke(0x124340);
    check(word(c,2)==guest_heap && load(0x45f1fc)==guest_heap+128);
    bytes=0xffffffff; std::memcpy(&c.r[4],&bytes,4); invoke(0x124340);
    check(word(c,2)==0 && load(0x45f1fc)==guest_heap+128);
    bytes=0xa00000-128; std::memcpy(&c.r[4],&bytes,4); invoke(0x124340);
    check(word(c,2)==guest_heap+128 && load(0x45f1fc)==0x1200000);
    bytes=1; std::memcpy(&c.r[4],&bytes,4); invoke(0x124340); check(word(c,2)==0);
    std::cout << "ABI checks OK: aliases, bounds, scalar return, callback isolation, memcpy, sqrt, guest FMS/TmpBuff/globals, allocation exhaustion, fail-closed init\n";
}
}
namespace cvs2::recomp { int fpu_test(PS2Runtime &, uint8_t *, const char *); }

int main(int argc, char **argv) {
    try {
        cvs2::recomp::GameConfig game;
        if (game_mode) {
            game = cvs2::recomp::load_game_config(argc, argv);
            if (game.help) return 0;
            cvs2::recomp::open_game_log(game);
            cvs2::recomp::check_game_disc(game);
        }
        cvs2::recomp::init_texture_pack();   // P114: CVS2_TEXPACK (the player sets it from the enabled texture pack)
        if (game_mode || argc > 2) {
            // Configure paths before binding IOP: syncCoreSubsystems initializes
            // the card service and must never create mc0 beside the executable.
            auto paths = PS2Runtime::getIoPaths();
            // P97: a disc image is the runtime's cdImage (sceCdRead) and sceCdSearchFile is answered from it
            // (disc_image.cpp); the CD root is then only the image's folder.
            const std::string disc = game_mode ? game.disc : argv[2];
            if (cvs2::recomp::is_disc_image(disc)) {
                if (!game_mode) std::fprintf(stderr, "[probe] disc image: %s\n", cvs2::recomp::check_disc_image(disc).c_str());
                paths.cdImage = std::filesystem::absolute(disc);
                paths.cdRoot = paths.cdImage.parent_path();
            } else paths.cdRoot = disc;
            if (game_mode) paths.mcRoot = std::filesystem::path(game.save_dir) / "mc0";
            else if (const char *save = std::getenv("PORT_SAVE_DIR"))
                paths.mcRoot = std::filesystem::path(save) / "mc0";
            PS2Runtime::setIoPaths(paths);
        }
        // P102: reports (player always, probe with CVS2_PROBE_REPORT); the cards are copied before the runtime opens them.
        if (game_mode && !std::getenv("CVS2_NO_REPORTS")) {
            report_root = (std::filesystem::path(game.save_dir) / "reports").string();
            report_save = game.save_dir;
        } else if (const char *dir = game_mode ? nullptr : std::getenv("CVS2_PROBE_REPORT")) report_root = dir;
        if (!report_root.empty()) {
            report_cards = (std::filesystem::path(report_root) / ".session-cards").string();
            const char *save = std::getenv("PORT_SAVE_DIR");
            report_copy_cards(game_mode ? std::filesystem::path(game.save_dir)
                                        : save ? std::filesystem::path(save) : std::filesystem::current_path());
            for (int sig : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT}) std::signal(sig, crash_signal);
        }
        PS2Runtime rt;
        if (!rt.memory().initialize()) throw std::runtime_error("RAM initialization failed");
        // PS2Runtime::initialize() (window setup, not used here) binds GS/VU/IOP
        // once. Unbound, the first GS stub binds lazily: sceGsResetGraph at
        // 0x13527C ran syncCoreSubsystems() -> resetIop() after the IRX loads
        // and dropped every IOP module, thread and RPC server (s77r, lldb).
        if (!rt.syncCoreSubsystems()) throw std::runtime_error("core subsystem bind failed");
        auto ram = rt.memory().getRDRAM();
        report_ram = ram;
        if (!game_mode) abi_test(rt, ram);
        if (!game_mode && argc == 1) return 0;
        // P97: argv[1] / the game's ELF may be the disc image itself (SLUS_202.46 is read from it).
        std::vector<uint8_t> elf = cvs2::recomp::read_game_elf(game_mode ? game.elf_path : argv[1]);
        if (elf.size() < sizeof(Elf32_Ehdr)) throw std::runtime_error("ELF missing/truncated");
        if (!report_root.empty()) report_elf_sha = cvs2::recomp::sha256_hex(elf.data(), elf.size());
        Elf32_Ehdr h; std::memcpy(&h, elf.data(), sizeof h);
        if (std::memcmp(h.e_ident, "\177ELF\1\1", 6) || h.e_machine != EM_MIPS ||
            h.e_phentsize != sizeof(Elf32_Phdr)) throw std::runtime_error("expected ELF32 LE MIPS");
        for (unsigned i=0; i<h.e_phnum; ++i) {
            size_t off = size_t(h.e_phoff)+i*sizeof(Elf32_Phdr);
            if (off > elf.size() || sizeof(Elf32_Phdr) > elf.size()-off) throw std::runtime_error("bad program header");
            Elf32_Phdr p; std::memcpy(&p, elf.data()+off, sizeof p);
            if (p.p_type != PT_LOAD) continue;
            if (p.p_filesz > p.p_memsz || p.p_offset > elf.size() || p.p_filesz > elf.size()-p.p_offset)
                throw std::runtime_error("bad ELF segment");
            // ELF can legitimately load the reset vector at physical address 0.
            if (p.p_vaddr >= cvs2::recomp::ram_size ||
                p.p_memsz > cvs2::recomp::ram_size-p.p_vaddr)
                throw std::runtime_error("ELF segment outside RAM");
            if (p.p_memsz && p.p_vaddr < cvs2::recomp::guest_heap+0x1700000 &&
                uint64_t(p.p_vaddr)+p.p_memsz > cvs2::recomp::guest_heap)
                throw std::runtime_error("ELF overlaps probe guest heap arena");
            auto dest = ram+p.p_vaddr;
            std::memset(dest, 0, p.p_memsz);
            std::memcpy(dest, elf.data()+p.p_offset, p.p_filesz);
        }
        cvs2_register_closure(rt);
        cvs2::recomp::install(rt);
        if (const char *d = game_mode ? game.disc.c_str() : argc > 2 ? argv[2] : nullptr; d && cvs2::recomp::is_disc_image(d))
            std::fprintf(stderr, "[probe] disc image: %d sceCdSearchFile binding (P97)\n", cvs2::recomp::install_disc_image(rt, d));
        if (!game_mode) {
            if (const char *value = std::getenv("CVS2_PROBE_DISPATCH_TEST")) {
                char *end = nullptr;
                const unsigned long address = std::strtoul(value, &end, 0);
                if (!value[0] || !end || *end || address > 0xFFFFFFFFul)
                    throw std::runtime_error("invalid CVS2_PROBE_DISPATCH_TEST address");
                auto body = rt.lookupFunction(static_cast<uint32_t>(address));
                if (!body) throw std::runtime_error("dispatch test body missing");
                R5900Context test{};
                body(ram, &test, &rt);
                std::cout << "DISPATCH TEST address 0x" << std::hex << address << " pc 0x" << test.pc
                          << std::dec << '\n';
                return 0;
            }
        }
        { int n = cvs2::recomp::install_sound(rt, game_mode ? game.disc.c_str() : argc > 2 ? argv[2] : nullptr); std::fprintf(stderr, "[probe] sound HLE: %d sd*N bindings (P05)\n", n); }
        install_native_bodies(rt);  // P85: CVS2_NATIVE_BODIES=1 / CVS2_NATIVE_CHECK=<n>, after the HLE overrides
        // P07: the EE FPU rounds toward zero (cvt.w.s truncates). PS2Recomp's ps2_f* macros model
        // denormal flush and Inf/NaN clamping but compute normal results in the host round mode, and
        // FPU_CVT_W_S is nearbyintf (current mode). The guest runs on this thread (EeScheduler::run),
        // so set the host mode here; FPCR/MXCSR is per thread, the GS worker carries it per command.
        // CVS2_FPU_NEAREST=1 keeps the host's round-to-nearest (A/B against the pre-P07 picture).
        if (!std::getenv("CVS2_FPU_NEAREST")) std::fesetround(FE_TOWARDZERO);
        if (const char *path = std::getenv("CVS2_FPU_TEST")) return cvs2::recomp::fpu_test(rt, ram, path);
        cvs2::recomp::vu1_native_install(rt);  // P92: native VU1 microprograms (CVS2_VU1_NATIVE=0: stock core)
        if (const char *path = game_mode ? nullptr : std::getenv("CVS2_VU1_REPLAY")) return cvs2::recomp::vu1_replay(rt, ram, path);  // P91
        if (!game_mode) cvs2::recomp::vu1_trace_install(rt);  // P91 CVS2_VU1_TRACE
        rt.gs().setRasterBackend(std::make_unique<cvs2::recomp::GsWorkerBackend>(std::make_unique<cvs2::recomp::GsRasterBackend>()));  // P51: own banded raster on a GS thread
        R5900Context c{};
        uint32_t sp=0x1fff000, gp=0x3f7c70;
        std::memcpy(&c.r[29], &sp, 4); std::memcpy(&c.r[28], &gp, 4);
        c.pc=0x1450e0;
        if (!rt.hasFunction(c.pc)) throw std::runtime_error("main missing from closure");
        // main is EeScheduler's main thread (id 1); VBlankStart events are
        // delivered by the scheduler's own clock. Blocking HLE calls unwind to
        // run() and resume at the thread's pc. A watchdog stops the run when
        // no thread can make progress (e.g. a missing body left it dormant).
        EeScheduler &ee = rt.eeScheduler();
        ee.reset(ram, c);
        state_ee = &ee;
        if (const char *path = game_mode ? nullptr : std::getenv("CVS2_PROBE_TITLE_ENTRY")) {
            title_entry_path = path;
            if (title_entry_path.empty()) throw std::runtime_error("CVS2_PROBE_TITLE_ENTRY needs a path");
            if (!rt.hasFunction(0x002D64B0)) throw std::runtime_error("demo_wait00 missing from closure");
            guest_demo_wait00 = rt.lookupFunction(0x002D64B0);
            if (!rt.replaceFunction(0x002D64B0, title_entry_demo_wait00))
                throw std::runtime_error("demo_wait00 capture wrap rejected");
        }
        if (const char *path = game_mode ? nullptr : std::getenv("CVS2_PROBE_TITLE_DRAW")) {
            if (const char *value = std::getenv("CVS2_PROBE_TITLE_DRAW_FLIP"))
                title_draw_flip = std::strtoull(value, nullptr, 0);
            title_draw_trace = std::fopen(path, "w");
            if (!title_draw_trace) throw std::runtime_error("title draw trace not writable");
            guest_draw_work_model_sub = rt.lookupFunction(0x0013D500);
            guest_flExecuteClay = rt.lookupFunction(0x00129E80);
            if (!guest_draw_work_model_sub || !guest_flExecuteClay ||
                !rt.replaceFunction(0x0013D500, title_trace_draw_work_model_sub) ||
                !rt.replaceFunction(0x00129E80, title_trace_flExecuteClay))
                throw std::runtime_error("title draw trace wrap rejected");
        }
        // crt0 _InitSys 0x10BFE8 -> InitThread 0x104C00 ends with
        // ChangeThreadPriority(GetThreadId(), 1) (0x104CB4); the probe enters
        // at main, so apply it here. At priority 0, ADXM_SetupThrd copies
        // main's ReferThreadStatus priority into CreateThread (adxm_SetupSafeThrd
        // 0x2F0CC4) and all three ADX threads fail with -403 (s77r, lldb).
        // InitThread's priority-0 topThread is not created.
        int old_prio = 0;
        if (ee.changePriority(EeScheduler::kMainThreadId, 1, false, old_prio) < 0)
            throw std::runtime_error("main priority 1 rejected");
        // CVS2_PROBE_SECONDS sets the watchdog (default 20 s); flFlip entries
        // are sampled once per second so a stalled frame loop shows as a
        // flat count (s80r).
        int seconds = 20;
        const char *pad_env = game_mode ? "live" : std::getenv("CVS2_PROBE_PAD");
        pad_live = game_mode || (pad_env && std::string(pad_env) == "live");
        if (pad_live) { seconds = 24 * 3600; live_ee = &ee; }  // interactive: Esc or window close ends it
        if (const char *env = game_mode ? nullptr : std::getenv("CVS2_PROBE_SECONDS")) seconds = std::max(1, std::atoi(env));
        if (pad_env) {
            if (!pad_live) parse_pad_script(pad_env);
            if (pad_live)
                if (const char *rec = game_mode ? nullptr : std::getenv("CVS2_PROBE_PAD_RECORD")) {
                    if (!(pad_rec = std::fopen(rec, "w"))) throw std::runtime_error(std::string("CVS2_PROBE_PAD_RECORD not writable: ") + rec);
                    std::fprintf(stderr, "[probe] recording pad input to %s\n", rec);
                }
            if (!pad_live && !pad_per_port) {}
            else if (rt.hasFunction(0x0010DE30)) {  // scePadRead (config/symbol_addrs.txt)
                guest_scePadRead = rt.lookupFunction(0x0010DE30);
                if (!rt.replaceFunction(0x0010DE30, live_scePadRead)) throw std::runtime_error("scePadRead wrap rejected");
            } else std::fprintf(stderr, "[probe] scePadRead 0x10DE30 not bound: live pad 1 mirrors pad 0\n");
            cvs2::recomp::on_flip = pad_on_flip;
        }
        session_rec = pad_live && !report_root.empty();
        if (const char *test_pad = game_mode ? std::getenv("CVS2_GAME_TEST_PAD") : nullptr) parse_pad_script(test_pad);
        install_staff_credit(rt);
        install_force_fail(rt);  // P102 test aid, after every other wrap
        if (const char *env = game_mode ? nullptr : std::getenv("CVS2_PROBE_PNG")) {
            png_out_path = env;
        }
        if (const char *env = game_mode ? nullptr : std::getenv("CVS2_PROBE_PNG_FLIP")) {
            if (std::strchr(env, ',')) { for (const char *q = env; *q; ) { char *e; png_flip_list.push_back(std::strtoull(q, &e, 0)); q = *e ? e + 1 : e; } }
            else png_target_flip = std::strtoull(env, nullptr, 0);
        }
        if (const char *path = game_mode ? nullptr : std::getenv("CVS2_PROBE_STATE_HASH")) {
            if (!(state_trace = std::fopen(path, "w"))) throw std::runtime_error("state trace not writable");
            std::fputs("flip,sys_ptr,sys_mode,fight_nodes,sys_hash,plw0_hash,plw1_hash,frame_hash\n", state_trace);
            if (const char *stop = std::getenv("CVS2_PROBE_STOP_FLIP")) {
                char *end = nullptr;
                state_stop_flip = std::strtoull(stop, &end, 0);
                if (!state_stop_flip || !end || *end) throw std::runtime_error("invalid CVS2_PROBE_STOP_FLIP");
            }
        }
        // P99: the player presents too (render_on_flip; the state trace and PNG hooks stay probe-only). P96 left
        // this probe-only, so cvs2 opened no window.
        cvs2::recomp::on_flip_post = trace_on_flip;
        std::atomic<bool> watchdog{false};
        // Sys 0x3F2570 (pointer, gp_rel): auto_load 0x344B60 dispatches on
        // byte Sys+2 through auto_load_jmp__121; bytes 0..3 are printed with
        // each sample (unsynchronized debug read).
        if (!game_mode) std::thread([&ee, &watchdog, seconds, ram] {
            uint64_t last_flips = ~0ull; int stalled = 0;
            for (int i = 1; i <= seconds; ++i) {
                std::this_thread::sleep_for(std::chrono::seconds(1));
                // Stall report (P34): no new flFlip for 3 s -> print each EE thread once, so a hang leaves evidence
                // even if the run must be killed. The snapshot is published at scheduler checkpoints, so a guest
                // spin loop shows the last published state.
                uint64_t flips_now = cvs2::recomp::flip_count();
                stalled = (flips_now > 0 && flips_now == last_flips) ? stalled + 1 : 0;  // armed after the first flip: boot has none
                last_flips = flips_now;
                if (stalled == 3) {
                    auto st = ee.snapshot();
                    std::cout << "[probe] STALL: flips stuck at " << flips_now << " for 3 s, running thread "
                              << st.runningThreadId << std::endl;
                    for (auto &t : st.threads)
                        std::cout << "  thread " << t.id << " pc 0x" << std::hex << t.pc << " ra 0x" << t.ra
                                  << std::dec << " status " << int(t.status) << " wait " << int(t.waitReason) << std::endl;
                    if (!report_root.empty()) {  // P102: report and stop (CVS2_PROBE_REPORT)
                        write_report("stall", "no flFlip for 3 s", 0);
                        force_release = true;
                        break;
                    }
                }
                uint32_t sys = 0; std::memcpy(&sys, ram + 0x3f2570, 4);
                std::cout << "  t+" << i << "s flips " << cvs2::recomp::flip_count() << " Sys[0..3]";
                for (uint32_t b = 0; b < 4 && sys && sys < 0x2000000; ++b) std::cout << ' ' << int(ram[sys + b]);
                std::cout << " SelWork[0,2,c,18]=" << int(ram[0x470230]) << ',' << int(ram[0x470232])
                          << ',' << (int(ram[0x47023c]) | (int(ram[0x47023d]) << 8))
                          << ',' << int(ram[0x470248]) << std::endl;
            }
            watchdog = true; ee.requestStop();
        }).detach();
        // P102: the player's freeze watchdog. No flFlip for CVS2_STALL_SECONDS (default 10) once the first frame is
        // out -> report, then stop. A guest stuck in a loop never returns to the scheduler, so if run() has not
        // returned 10 s later the process exits (the report is on disk and the path is in game.log).
        if (game_mode && !report_root.empty()) {
            const char *env = std::getenv("CVS2_STALL_SECONDS");
            const int limit = std::max(2, env ? std::atoi(env) : 10);
            std::thread([&ee, limit] {
                uint64_t last = ~0ull; int stalled = 0;
                while (!report_done && !run_returned) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    const uint64_t now = cvs2::recomp::flip_count();
                    stalled = (now > 0 && now == last) ? stalled + 1 : 0;
                    last = now;
                    if (stalled < limit || run_returned) continue;
                    write_report("stall", "no flFlip for " + std::to_string(limit) + " s", 0);
                    force_release = true;
                    ee.requestStop();
                    for (int i = 0; i < 100 && !run_returned; ++i) std::this_thread::sleep_for(std::chrono::milliseconds(100));
                    if (!run_returned) {
                        std::cerr << "[report] the game is stuck and does not stop; exiting. Report: " << report_path << std::endl;
                        std::_Exit(3);
                    }
                    return;
                }
            }).detach();
        }
        try {
            ee.run();
        } catch (const cvs2::recomp::Unimplemented &e) {
            run_returned = true;
            write_report("unimplemented", e.what(), e.address);
            throw;
        } catch (const std::exception &e) {
            run_returned = true;
            write_report("exception", e.what(), 0);
            throw;
        }
        run_returned = true;
        if (!game_mode) native_bodies_report();
        if (state_trace) { std::fclose(state_trace); state_trace = nullptr; }
        if (pad_rec) { for (int i = 0; i < 2; ++i) rec_emit(i, cvs2::recomp::flip_count()); std::fputc('\n', pad_rec); std::fclose(pad_rec); pad_rec = nullptr; }
        if (game_mode) {
            cvs2::recomp::save_game_config(game);  // P99: window size, fullscreen
            if (report_done) {
                cvs2::recomp::game_error("The game stopped responding. A report was saved to:\n" + report_path);
                return 1;
            }
            if (!user_quit) {
                const std::string where = write_report("stopped", "the game stopped without a quit request", 0);
                cvs2::recomp::game_error("The game stopped unexpectedly." + (where.empty() ? std::string() : "\nA report was saved to:\n" + where));
                return 1;
            }
            return 0;
        }
        auto snap = ee.snapshot();
        cvs2::recomp::vu1_trace_finish();  // P91
        cvs2::recomp::vu1_native_report();  // P92
        std::cout << (watchdog ? "WATCHDOG STOP" : "SCHEDULER STOPPED") << ": vsync tick "
                  << ee.currentVSyncTick() << ", flips " << cvs2::recomp::flip_count() << ", running thread " << snap.runningThreadId << '\n';
        for (auto &t : snap.threads)
            std::cout << "  thread " << t.id << " pc 0x" << std::hex << t.pc << " ra 0x" << t.ra
                      << std::dec << " status " << int(t.status) << " wait " << int(t.waitReason) << '\n';
        auto iop = rt.iopDebugSnapshot();
        std::cout << "  iop cycles " << iop.emulatorCycles << " insns " << iop.emulatorInstructions
                  << " modules " << iop.emulatorLoadedModules << " threads " << iop.emulatorThreads
                  << " rpc servers " << iop.emulatorRpcServers << '\n';
        for (auto &d : iop.diagnostics) std::cout << "  iop: " << d << '\n';
        std::cout << (title_entry_captured ? "title entry captured\n" : "title not reached\n");
        return user_quit || state_trace_complete || title_entry_captured ? 0 : watchdog ? 4 : 2;  // explicit stop is success
    } catch (const cvs2::recomp::Unimplemented &e) {
        const std::string where = report_done ? "\nA report was saved to:\n" + report_path : std::string();
        if (game_mode) { cvs2::recomp::game_error(e.what() + where); return 1; }
        std::cout << "FIRST UNIMPLEMENTED: " << e.what() << " 0x" << std::hex << e.address << '\n';
        return 2;
    } catch (const std::exception &e) {
        const std::string where = report_done ? "\nA report was saved to:\n" + report_path : std::string();
        if (game_mode) { cvs2::recomp::game_error(e.what() + where); return 1; }
        std::cerr << e.what() << '\n'; return 1;
    }
}
