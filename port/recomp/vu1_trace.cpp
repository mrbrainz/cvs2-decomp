// P91 VU1 execution trace. The unit of work is one VU1 microprogram execution: PS2Recomp starts VU1 from VIF1
// MSCAL/MSCALF (execute at a start PC) and MSCNT (resume), through PS2Memory's public MSCAL/MSCNT callbacks,
// whichever route started the VIF1 DMA (sceDmaSend 0x1024C8 or a direct D1_CHCR write, ps2_memory.cpp
// writeIORegister). With CVS2_VU1_TRACE set, the probe replaces both callbacks with copies of the runtime's own
// (ps2_runtime.cpp: D/T bits from the current EE context's vu0_fbrst, VU1Interpreter::execute / resume with
// 65536 cycles, VPU_STAT bits back) that also record each execution. GIF output is tapped by wrapping the GIF
// arbiter's process function around the runtime's own GS::processGIFPacket. PS2Recomp is used through its
// public API only.
//
// CVS2_VU1_TRACE=<dir>: inventory.txt (one line per distinct VU1 code image: executions, start PCs, TOP values,
//   EE pc/ra that started it, first flip) and code_<fnv>.bin (the 16 KB code memory). Matching images to the
//   flib shader descriptors: tools/vu1_inventory.py.
// CVS2_VU1_TRACE_FLIPS=A-B: also run_<flip>.vu1x per flip: every execution's inputs (kind, start PC, TOP, ITOP,
//   D/T bits, code image, VU1State, 16 KB data memory) and outputs (GIF packets, VU1State, data memory hash).
// CVS2_VU1_REPLAY=<file or dir>: replays each flip's executions as one sequence on the probe's fresh runtime (through
//   the P92 native programs, vu1_native.cpp, unless CVS2_VU1_NATIVE=0) and
//   exits 0 only if every compared execution gives the same packets, data memory and VU1State. The stock VU1
//   core keeps an XGKICK in flight across executions (two cycles per qword; finishXgkick can run in the next
//   execution), so the first execution of each file is a warm-up: its inputs are restored in full and its
//   output may hold a kick started before recording. Later executions restore only what VIF1 writes between
//   executions (data memory, and code when the image changes) and must match.
#include "runtime/ee_scheduler.h"
#include "override_abi.h"
#include "vu1_native.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace cvs2::recomp {
namespace {
constexpr char kMagic[8] = {'C', 'V', 'S', '2', 'V', 'U', '1', 'X'};
constexpr uint32_t kVersion = 1;

uint64_t fnv(const void *data, size_t n, uint64_t h = 1469598103934665603ull) {
    const uint8_t *p = static_cast<const uint8_t *>(data);
    for (size_t i = 0; i < n; ++i) { h ^= p[i]; h *= 1099511628211ull; }
    return h;
}

struct Exec {
    uint32_t kind = 0, pc = 0, top = 0, itop = 0, dbit = 0, tbit = 0, ee_pc = 0, ee_ra = 0;
    uint64_t code = 0, data_after = 0;
    std::vector<uint8_t> state_before, data_before, state_after;
    std::vector<std::vector<uint8_t>> packets;
};

void put32(std::ostream &o, uint32_t v) { o.write(reinterpret_cast<const char *>(&v), 4); }
void put64(std::ostream &o, uint64_t v) { o.write(reinterpret_cast<const char *>(&v), 8); }
void put_blob(std::ostream &o, const std::vector<uint8_t> &b) { put32(o, uint32_t(b.size())); o.write(reinterpret_cast<const char *>(b.data()), std::streamsize(b.size())); }
uint32_t get32(std::istream &i) { uint32_t v = 0; i.read(reinterpret_cast<char *>(&v), 4); return v; }
uint64_t get64(std::istream &i) { uint64_t v = 0; i.read(reinterpret_cast<char *>(&v), 8); return v; }
std::vector<uint8_t> get_blob(std::istream &i) {
    const uint32_t n = get32(i);
    if (!i || n > (64u << 20)) { i.setstate(std::ios::failbit); return {}; }
    std::vector<uint8_t> b(n);
    i.read(reinterpret_cast<char *>(b.data()), std::streamsize(n));
    return b;
}
void write_exec(std::ostream &o, const Exec &e) {
    for (uint32_t v : {e.kind, e.pc, e.top, e.itop, e.dbit, e.tbit, e.ee_pc, e.ee_ra}) put32(o, v);
    put64(o, e.code); put64(o, e.data_after);
    put_blob(o, e.state_before); put_blob(o, e.data_before); put_blob(o, e.state_after);
    put32(o, uint32_t(e.packets.size()));
    for (auto &p : e.packets) put_blob(o, p);
}
bool read_exec(std::istream &i, Exec &e) {
    for (uint32_t *v : {&e.kind, &e.pc, &e.top, &e.itop, &e.dbit, &e.tbit, &e.ee_pc, &e.ee_ra}) *v = get32(i);
    e.code = get64(i); e.data_after = get64(i);
    e.state_before = get_blob(i); e.data_before = get_blob(i); e.state_after = get_blob(i);
    e.packets.resize(get32(i));
    for (auto &p : e.packets) p = get_blob(i);
    return bool(i);
}
// VU1State equality without `cycles`: the stock core copies its own running cycle total into it, which starts
// at 0 on a fresh runtime; nothing it outputs depends on the absolute value (relative pipeline and XGKICK timing).
bool same_state(const VU1State &s, const std::vector<uint8_t> &recorded) {
    if (recorded.size() != sizeof(VU1State)) return false;
    VU1State r; std::memcpy(&r, recorded.data(), sizeof r);
    VU1State a = s;
    r.cycles = a.cycles = 0;
    return !std::memcmp(&a, &r, sizeof r);
}
std::vector<uint8_t> state_bytes(VU1Interpreter &vu) {
    std::vector<uint8_t> b(sizeof(VU1State)); std::memcpy(b.data(), &vu.state(), sizeof(VU1State)); return b;
}

// Packet tap around the runtime's own arbiter target.
std::vector<std::vector<uint8_t>> *capture = nullptr;
bool forward_to_gs = true;
void install_tap(PS2Runtime &rt) {
    PS2Runtime *r = &rt;
    rt.gifArbiter().setProcessPacketFn([r](const uint8_t *data, uint32_t size) {
        if (capture) capture->emplace_back(data, data + size);
        if (forward_to_gs) r->gs().processGIFPacket(data, size);
    });
}

struct ImageInfo {
    uint64_t first_flip = 0, executions = 0, resumes = 0;
    std::set<uint32_t> pcs, tops;
    std::set<std::pair<uint32_t, uint32_t>> callers;
};
std::string trace_dir;
uint64_t rec_from = 1, rec_to = 0;
std::map<uint64_t, ImageInfo> images;
uint64_t inventory_written_flip = 0;
std::ofstream run_file;
uint64_t run_flip = 0;
uint32_t run_count = 0;
R5900Context fallback_context{};

void write_inventory() {
    std::ofstream o(trace_dir + "/inventory.txt");
    o << "# code_fnv executions resumes first_flip start_pcs tops ee_pc/ra (P91 vu1_trace.cpp)\n";
    char buf[64];
    for (auto &[h, info] : images) {
        std::snprintf(buf, sizeof buf, "%016llx", static_cast<unsigned long long>(h));
        o << buf << ' ' << info.executions << ' ' << info.resumes << ' ' << info.first_flip << ' ';
        bool first = true;
        for (uint32_t pc : info.pcs) { std::snprintf(buf, sizeof buf, "%s%x", first ? "" : ",", pc); o << buf; first = false; }
        o << ' '; first = true;
        for (uint32_t t : info.tops) { std::snprintf(buf, sizeof buf, "%s%x", first ? "" : ",", t); o << buf; first = false; }
        o << ' '; first = true;
        int shown = 0;
        for (auto &[pc, ra] : info.callers) {
            if (++shown > 8) { o << ",..."; break; }
            std::snprintf(buf, sizeof buf, "%s%x/%x", first ? "" : ",", pc, ra); o << buf; first = false;
        }
        o << '\n';
    }
}

void traced_run(PS2Runtime *rt, bool resume, uint32_t pc, uint32_t top, uint32_t itop) {
    R5900Context *ctx = rt->eeScheduler().currentContext();
    if (!ctx) ctx = &fallback_context;
    VU1Interpreter &vu = rt->vu1();
    PS2Memory &mem = rt->memory();
    vu.state().dBitEnabled = (ctx->vu0_fbrst & (1u << 10)) != 0u;
    vu.state().tBitEnabled = (ctx->vu0_fbrst & (1u << 11)) != 0u;

    const uint64_t flip = flip_count();
    const uint64_t code = fnv(mem.getVU1Code(), PS2_VU1_CODE_SIZE);
    ImageInfo &info = images[code];
    if (!info.executions && !info.resumes) {
        info.first_flip = flip;
        char name[64]; std::snprintf(name, sizeof name, "/code_%016llx.bin", static_cast<unsigned long long>(code));
        std::ofstream(trace_dir + name, std::ios::binary).write(reinterpret_cast<const char *>(mem.getVU1Code()), PS2_VU1_CODE_SIZE);
    }
    ++(resume ? info.resumes : info.executions);
    if (!resume) info.pcs.insert(pc);
    info.tops.insert(top);
    if (info.callers.size() < 64) info.callers.insert({ctx->pc, word(*ctx, 31)});
    if (flip != inventory_written_flip && (flip % 300 == 0 || info.executions + info.resumes == 1)) {
        inventory_written_flip = flip;
        write_inventory();
    }

    const bool record = flip >= rec_from && flip <= rec_to;
    Exec e;
    std::vector<std::vector<uint8_t>> packets;
    if (record) {
        if (flip != run_flip || !run_file.is_open()) {
            if (run_file.is_open()) run_file.close();
            char name[64]; std::snprintf(name, sizeof name, "/run_%06llu.vu1x", static_cast<unsigned long long>(flip));
            run_file.open(trace_dir + name, std::ios::binary);
            run_file.write(kMagic, 8); put32(run_file, kVersion);
            run_flip = flip; run_count = 0;
        }
        e.kind = resume; e.pc = pc; e.top = top; e.itop = itop;
        e.dbit = vu.state().dBitEnabled; e.tbit = vu.state().tBitEnabled;
        e.ee_pc = ctx->pc; e.ee_ra = word(*ctx, 31); e.code = code;
        e.state_before = state_bytes(vu);
        e.data_before.assign(mem.getVU1Data(), mem.getVU1Data() + PS2_VU1_DATA_SIZE);
        capture = &packets;
    }
    vu1_run(*rt, resume, pc, top, itop);  // P92: stock core unless CVS2_VU1_NATIVE=1 (see vu1_trace_install)
    capture = nullptr;
    ctx->vu0_vpu_stat = (ctx->vu0_vpu_stat & ~0x0600u) | (vu.state().stoppedByD ? 0x0200u : 0u) |
                        (vu.state().stoppedByT ? 0x0400u : 0u);
    if (record) {
        e.packets = std::move(packets);
        e.state_after = state_bytes(vu);
        e.data_after = fnv(mem.getVU1Data(), PS2_VU1_DATA_SIZE);
        write_exec(run_file, e);
        ++run_count;
    } else if (run_file.is_open() && flip > rec_to) {
        run_file.close();
    }
}
}  // namespace

bool vu1_trace_active() { return !trace_dir.empty(); }

void vu1_trace_install(PS2Runtime &rt) {
    const char *dir = std::getenv("CVS2_VU1_TRACE");
    if (!dir || !*dir) return;
    trace_dir = dir;
    std::filesystem::create_directories(trace_dir);
    if (const char *flips = std::getenv("CVS2_VU1_TRACE_FLIPS")) {
        unsigned long long a = 0, b = 0;
        if (std::sscanf(flips, "%llu-%llu", &a, &b) == 2) { rec_from = a; rec_to = b; }
        else if (std::sscanf(flips, "%llu", &a) == 1) rec_from = rec_to = a;
    }
    install_tap(rt);
    if (!std::getenv("CVS2_VU1_NATIVE")) vu1_native_set_enabled(false);  // P92: record the stock core by default
    PS2Runtime *r = &rt;
    rt.memory().setVu1MscalCallback([r](uint32_t pc, uint32_t top, uint32_t itop) { traced_run(r, false, pc, top, itop); });
    rt.memory().setVu1MscntCallback([r](uint32_t top, uint32_t itop) { traced_run(r, true, 0, top, itop); });
    std::fprintf(stderr, "[vu1] trace to %s (flips %llu-%llu recorded)\n", trace_dir.c_str(),
                 static_cast<unsigned long long>(rec_from), static_cast<unsigned long long>(rec_to));
}

void vu1_trace_finish() {
    if (trace_dir.empty()) return;
    write_inventory();
    if (run_file.is_open()) run_file.close();
}

// P92 CVS2_VU1_DIFF=<rounds>: instead of comparing with the recording, run every recorded execution from its
// recorded inputs once on the stock core and once on the native programs and compare packets, data memory and
// VU1State. Round 0 uses the inputs as recorded; each further round replaces some float-looking data words
// (exponent 0x60..0x9F: vertices, matrices, not counts or GIF tags) with special values (signed zeros,
// denormals, FLT_MIN/MAX, Inf, NaN, near-overflow), so the rare rounding/flag paths run too.
namespace {
int vu1_diff(PS2Runtime &rt, const std::vector<std::string> &files, const std::string &dir, int rounds) {
    VU1Interpreter &vu = rt.vu1();
    PS2Memory &mem = rt.memory();
    static const uint32_t specials[] = {0x00000000u, 0x80000000u, 0x00000001u, 0x807FFFFFu, 0x00800000u, 0x80800000u,
                                        0x7F7FFFFFu, 0xFF7FFFFFu, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7F000000u,
                                        0xFEFFFFFFu, 0x01000000u, 0x3F800000u, 0xBF800000u};
    uint64_t seed = 0x92;
    auto rnd = [&seed]() { seed = seed * 6364136223846793005ull + 1442695040888963407ull; return uint32_t(seed >> 33); };
    int compared = 0, bad = 0, native = 0;
    for (int round = 0; round < rounds; ++round)
        for (const std::string &f : files) {
            std::ifstream in(f, std::ios::binary);
            char magic[8]; in.read(magic, 8);
            if (!in || std::memcmp(magic, kMagic, 8) || get32(in) != kVersion) { ++bad; continue; }
            uint64_t loaded_code = 0;
            for (uint32_t n = 0;; ++n) {
                Exec e;
                if (in.peek() == EOF || !read_exec(in, e)) break;
                if (e.code != loaded_code) {
                    char name[64]; std::snprintf(name, sizeof name, "/code_%016llx.bin", static_cast<unsigned long long>(e.code));
                    std::ifstream c(dir + name, std::ios::binary);
                    c.read(reinterpret_cast<char *>(mem.getVU1Code()), PS2_VU1_CODE_SIZE);
                    mem.markVU1CodeModified();
                    loaded_code = e.code;
                }
                std::vector<uint8_t> data = e.data_before;
                data.resize(PS2_VU1_DATA_SIZE);
                if (round) {
                    for (int k = 0, hits = 0; k < 4096 && hits < 24; ++k) {
                        const uint32_t at = (rnd() % (PS2_VU1_DATA_SIZE / 4)) * 4;
                        uint32_t w; std::memcpy(&w, &data[at], 4);
                        const uint32_t ex = (w >> 23) & 0xFFu;
                        if (ex < 0x60u || ex > 0x9Fu) continue;
                        const uint32_t s = specials[rnd() % (sizeof specials / sizeof *specials)];
                        std::memcpy(&data[at], &s, 4);
                        ++hits;
                    }
                }
                std::vector<std::vector<uint8_t>> out[2];
                std::vector<uint8_t> data_out[2];
                VU1State state_out[2];
                for (int side = 0; side < 2; ++side) {
                    vu1_native_set_enabled(side == 1);
                    std::memcpy(mem.getVU1Data(), data.data(), PS2_VU1_DATA_SIZE);
                    std::memcpy(&vu.state(), e.state_before.data(), std::min(e.state_before.size(), sizeof(VU1State)));
                    vu1_native_state_replaced();
                    vu.state().dBitEnabled = e.dbit; vu.state().tBitEnabled = e.tbit;
                    capture = &out[side];
                    vu1_run(rt, e.kind != 0, e.pc, e.top, e.itop);
                    capture = nullptr;
                    data_out[side].assign(mem.getVU1Data(), mem.getVU1Data() + PS2_VU1_DATA_SIZE);
                    state_out[side] = vu.state();
                }
                std::vector<uint8_t> stock_state(sizeof(VU1State));
                std::memcpy(stock_state.data(), &state_out[0], sizeof(VU1State));
                const bool ok = out[0] == out[1] && data_out[0] == data_out[1] && same_state(state_out[1], stock_state);
                ++compared;
                if (round && n && (out[0] != e.packets || !same_state(state_out[0], e.state_after))) ++native;  // mutation changed the output
                if (!ok && ++bad <= 20) {
                    std::printf("%s #%u round %d (%s pc %x): packets %s, data %s, state %s\n", f.c_str(), n, round,
                                e.kind ? "resume" : "execute", e.pc, out[0] == out[1] ? "same" : "DIFFERENT",
                                data_out[0] == data_out[1] ? "same" : "DIFFERENT",
                                same_state(state_out[1], stock_state) ? "same" : "DIFFERENT");
                    const uint8_t *a = reinterpret_cast<const uint8_t *>(&state_out[0]), *b = reinterpret_cast<const uint8_t *>(&state_out[1]);
                    for (size_t k = 0; k < offsetof(VU1State, cycles); ++k)
                        if (a[k] != b[k]) { std::printf("  first state byte %zu stock %02x native %02x\n", k, a[k], b[k]); break; }
                }
            }
        }
    vu1_native_set_enabled(true);
    std::printf("vu1_diff: %d executions compared over %d rounds (%d mutated executions changed the stock output), %d different\n",
                compared, rounds, native, bad);
    return bad || !compared ? 1 : 0;
}
}  // namespace

int vu1_replay(PS2Runtime &rt, uint8_t *, const char *path) {
    std::vector<std::string> files;
    if (std::filesystem::is_directory(path)) {
        for (auto &e : std::filesystem::directory_iterator(path))
            if (e.path().extension() == ".vu1x") files.push_back(e.path().string());
        std::sort(files.begin(), files.end());
    } else files.push_back(path);
    const std::string dir = std::filesystem::is_directory(path) ? std::string(path) : std::filesystem::path(path).parent_path().string();
    forward_to_gs = false;
    install_tap(rt);
    if (const char *rounds = std::getenv("CVS2_VU1_DIFF")) return vu1_diff(rt, files, dir, std::max(1, std::atoi(rounds)));
    VU1Interpreter &vu = rt.vu1();
    PS2Memory &mem = rt.memory();
    int bad = 0, compared = 0, warmup = 0, drift = 0;
    uint64_t packets_total = 0;
    for (const std::string &f : files) {
        std::ifstream in(f, std::ios::binary);
        char magic[8]; in.read(magic, 8);
        if (!in || std::memcmp(magic, kMagic, 8) || get32(in) != kVersion) { std::printf("%s: unreadable\n", f.c_str()); ++bad; continue; }
        vu.reset();
        vu1_native_state_replaced();
        uint64_t loaded_code = 0;
        for (uint32_t n = 0;; ++n) {
            Exec e;
            if (in.peek() == EOF || !read_exec(in, e)) break;
            if (e.code != loaded_code) {
                char name[64]; std::snprintf(name, sizeof name, "/code_%016llx.bin", static_cast<unsigned long long>(e.code));
                std::ifstream c(dir + name, std::ios::binary);
                c.read(reinterpret_cast<char *>(mem.getVU1Code()), PS2_VU1_CODE_SIZE);
                if (!c) { std::printf("%s: missing code image %s\n", f.c_str(), name); ++bad; break; }
                mem.markVU1CodeModified();  // the stock core caches decoded pairs per code generation
                loaded_code = e.code;
            }
            std::memcpy(mem.getVU1Data(), e.data_before.data(), std::min<size_t>(e.data_before.size(), PS2_VU1_DATA_SIZE));
            if (n == 0) {
                std::memcpy(&vu.state(), e.state_before.data(), std::min(e.state_before.size(), sizeof(VU1State)));
                vu1_native_state_replaced();
            }
            else if (!same_state(vu.state(), e.state_before)) {
                ++drift;
                std::printf("%s #%u: replayed VU1State differs from the recorded input\n", f.c_str(), n);
            }
            vu.state().dBitEnabled = e.dbit; vu.state().tBitEnabled = e.tbit;
            std::vector<std::vector<uint8_t>> out;
            capture = &out;
            vu1_run(rt, e.kind != 0, e.pc, e.top, e.itop);  // P92: native programs unless CVS2_VU1_NATIVE=0
            capture = nullptr;
            if (n == 0) { ++warmup; continue; }
            size_t same = 0;
            while (same < std::min(out.size(), e.packets.size()) && out[same] == e.packets[same]) ++same;
            const bool packets_ok = out.size() == e.packets.size() && same == out.size();
            const bool data_ok = fnv(mem.getVU1Data(), PS2_VU1_DATA_SIZE) == e.data_after;
            const bool state_ok = same_state(vu.state(), e.state_after);
            ++compared; packets_total += out.size();
            if (!state_ok && std::getenv("CVS2_VU1_REPLAY_DIFF")) {
                const uint8_t *a = reinterpret_cast<const uint8_t *>(&vu.state());
                std::printf("  state bytes differ:");
                for (size_t k = 0; k < std::min(e.state_after.size(), sizeof(VU1State)); ++k)
                    if (a[k] != e.state_after[k]) std::printf(" %zu:%02x/%02x", k, a[k], e.state_after[k]);
                std::printf("\n");
            }
            if (!(packets_ok && data_ok && state_ok)) {
                ++bad;
                std::printf("%s #%u (%s pc %x): packets %zu/%zu first difference %zu, data %s, state %s\n", f.c_str(), n,
                            e.kind ? "resume" : "execute", e.pc, out.size(), e.packets.size(), same,
                            data_ok ? "same" : "DIFFERENT", state_ok ? "same" : "DIFFERENT");
            }
        }
    }
    vu1_native_report();
    std::printf("vu1_replay: %d executions compared (%llu packets), %d warm-up, %d different, %d state drifts\n",
                compared, static_cast<unsigned long long>(packets_total), warmup, bad, drift);
    return bad || drift || !compared ? 1 : 0;
}
}  // namespace cvs2::recomp
