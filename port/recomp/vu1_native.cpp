// P92: native host code for the flib VU1 microprograms, entered from PS2Memory's public MSCAL/MSCNT callbacks
// (VU1 work starts from flPS2DmaInterrupt D1_CHCR writes, port/FLIB.md P91). The programs are translated by
// tools/recomp_vu1_native.py into port/build/vu1-native/vu1_programs.inc; this file identifies the loaded code
// image, runs the matching program from its entry pc and writes the VU1State back the way the stock core leaves
// it after a stop. Anything else runs on PS2Recomp's stock VU1Interpreter (used through its public API only).
//
// Hidden stock-core state. The stock core flushes its pipelines (including a running XGKICK) when a program stops,
// so between executions its only state outside VU1State is the working clip register, which execute() reloads
// from VU1State::clip but resume() keeps. Before the stock core resumes after a native execution (or after the
// replay wrote VU1State), sync_stock() runs a one-pair program through execute() to reload it, then restores
// VU1State. A stock execution that used its whole 65536-cycle budget would stop with pipelines in flight; the
// following resumes then stay on the stock core until it stops normally.
#include "vu1_native.h"
#include "vu1_native_ops.h"
#include "runtime/ee_scheduler.h"
#include <cfenv>
#include <cstdio>
#include <cstdlib>

namespace cvs2::recomp {
namespace {
namespace vu1n = cvs2::recomp::vu1n;

struct Range { uint32_t address, size; const uint8_t *code; };
struct Program { const char *name; const Range *ranges; int count; int (*run)(vu1n::Ctx &, uint32_t); bool guard; };

#if __has_include("vu1_programs.inc")
#include "vu1_programs.inc"
#else
static const Program kPrograms[] = {{nullptr, nullptr, 0, nullptr, false}};
static constexpr int kProgramCount = 0;
#endif

int enabled = -1;  // -1: not decided yet
uint64_t cached_generation = ~0ull;
const PS2Memory *cached_memory = nullptr;
const Program *cached_program = nullptr;
bool stock_needs_sync = false, stock_in_flight = false;
R5900Context fallback_context{};
struct Stats { uint64_t native = 0, stock = 0, stock_unknown = 0, stock_entry = 0, pairs = 0, kicks = 0, escapes = 0, aborts = 0; } stats;
std::vector<uint8_t> deferred;      // P110 kick guard: packets of the running guarded execution
std::vector<uint32_t> deferred_sizes;
uint8_t data_snapshot[PS2_VU1_DATA_SIZE];
uint64_t per_program[64][2];

const Program *identify(PS2Memory &mem) {
    const uint64_t generation = mem.getVU1CodeGeneration();
    if (generation == cached_generation && &mem == cached_memory) return cached_program;
    cached_generation = generation;
    cached_memory = &mem;
    cached_program = nullptr;
    const uint8_t *code = mem.getVU1Code();
    for (int i = 0; i < kProgramCount; ++i) {
        const Program &p = kPrograms[i];
        bool same = true;
        for (int r = 0; r < p.count && same; ++r)
            same = !std::memcmp(code + p.ranges[r].address, p.ranges[r].code, p.ranges[r].size);
        if (same) { cached_program = &p; break; }
    }
    return cached_program;
}

void sync_stock(PS2Runtime &rt) {
    // One pair "NOP[E] / NOP" then its delay pair: execute() reloads the working clip from VU1State::clip.
    static uint8_t code[16] = {0, 0, 0, 0, 0xFF, 0x02, 0x00, 0x40, 0, 0, 0, 0, 0xFF, 0x02, 0x00, 0x00};
    static uint8_t data[PS2_VU1_DATA_SIZE];
    VU1Interpreter &vu = rt.vu1();
    const VU1State saved = vu.state();
    vu.execute(code, sizeof code, data, sizeof data, rt.gs(), nullptr, 0, saved.top, saved.itop, 16);
    vu.state() = saved;
    stock_needs_sync = false;
}

void run_stock(PS2Runtime &rt, bool resume, uint32_t pc, uint32_t top, uint32_t itop) {
    VU1Interpreter &vu = rt.vu1();
    PS2Memory &mem = rt.memory();
    if (resume && stock_needs_sync) sync_stock(rt);
    stock_needs_sync = false;
    const uint64_t before = vu.state().cycles;
    if (resume)
        vu.resume(mem.getVU1Code(), PS2_VU1_CODE_SIZE, mem.getVU1Data(), PS2_VU1_DATA_SIZE, rt.gs(), &mem, top, itop, 65536);
    else
        vu.execute(mem.getVU1Code(), PS2_VU1_CODE_SIZE, mem.getVU1Data(), PS2_VU1_DATA_SIZE, rt.gs(), &mem, pc, top, itop, 65536);
    stock_in_flight = vu.state().cycles - before >= 65536;
    ++stats.stock;
}

bool run_native(PS2Runtime &rt, bool resume, uint32_t pc, uint32_t top, uint32_t itop) {
    if (stock_in_flight && resume) return false;
    PS2Memory &mem = rt.memory();
    const Program *prog = identify(mem);
    if (!prog) { ++stats.stock_unknown; return false; }
    VU1Interpreter &vu = rt.vu1();
    VU1State &s = vu.state();
    const uint32_t entry = resume ? s.pc : (pc & 0x3FFFu);
    vu1n::Ctx v;
    std::memcpy(v.vf, s.vf, sizeof v.vf);
    std::memcpy(v.vi, s.vi, sizeof v.vi);
    std::memcpy(v.acc, s.acc, sizeof v.acc);
    v.q = s.q; v.p = s.p; v.i = s.i; v.r = s.r; v.mac = s.mac; v.clip = s.clip; v.status = s.status;
    v.top = top; v.itop = itop;
    v.branchTarget = resume ? s.branchTarget : 0u;
    v.branchDelay = resume ? s.branchDelay : 0u;
    v.data = mem.getVU1Data(); v.memory = &mem; v.escape_pc = ~0u; v.pairs = 0; v.kicks = 0;
    v.dt_enabled = s.dBitEnabled || s.tBitEnabled;
    v.guard = prog->guard; v.kick_pending = false; v.kick_src = v.kick_qwords = 0; v.kick_pairs = 0;
    v.deferred = &deferred; v.deferred_sizes = &deferred_sizes;
    if (v.guard) {
        deferred.clear(); deferred_sizes.clear();
        std::memcpy(data_snapshot, v.data, PS2_VU1_DATA_SIZE);
    }
    v.vf[0][0] = v.vf[0][1] = v.vf[0][2] = 0.0f; v.vf[0][3] = 1.0f;  // execute() resets VF0; resume keeps it (always 0,0,0,1)
    const int previous = std::fegetround();
    std::fesetround(FE_TOWARDZERO);
    const int result = prog->run(v, entry);
    std::fesetround(previous);
    if (!result) { ++stats.stock_entry; return false; }  // entry pc unknown: nothing was changed
    if (result < 0) {
        // P110: a store may have reached a running kick's packet first. Undo the memory writes (no packet was
        // submitted and VU1State is untouched) and let the stock core run the execution.
        std::memcpy(v.data, data_snapshot, PS2_VU1_DATA_SIZE);
        if (++stats.aborts <= 4) std::fprintf(stderr, "[vu1] %s: store into a running XGKICK packet, stock core runs it\n", prog->name);
        return false;
    }
    if (v.guard && v.memory) {
        size_t offset = 0;
        for (uint32_t size : deferred_sizes) {
            v.memory->submitGifPacket(GifPathId::Path1, deferred.data() + offset, size);
            offset += size;
        }
    }
    std::memcpy(s.vf, v.vf, sizeof v.vf);
    std::memcpy(s.vi, v.vi, sizeof v.vi);
    std::memcpy(s.acc, v.acc, sizeof v.acc);
    s.q = v.q; s.p = v.p; s.i = v.i; s.r = v.r; s.mac = v.mac; s.clip = v.clip; s.status = v.status;
    s.top = top; s.itop = itop;
    s.pc = static_cast<uint32_t>(result - 1);
    s.ebit = false; s.haltAfterDelaySlot = false; s.stoppedByD = false; s.stoppedByT = false;
    s.branchPending = false; s.branchTarget = v.branchTarget; s.branchDelay = v.branchDelay;
    s.vi[0] = 0;
    stock_needs_sync = true;
    ++stats.native; stats.pairs += v.pairs; stats.kicks += v.kicks;
    const int index = static_cast<int>(prog - kPrograms);
    if (index < 64) ++per_program[index][resume];
    if (v.escape_pc != ~0u) {
        // JR to an address the translator did not know: the stock core continues from there (pipelines empty).
        if (++stats.escapes <= 4) std::fprintf(stderr, "[vu1] %s: JR to 0x%x, stock core continues\n", prog->name, v.escape_pc);
        s.pc = v.escape_pc;
        run_stock(rt, true, 0, top, itop);
    }
    return true;
}
}  // namespace

bool vu1_native_enabled() {
    if (enabled < 0) {
        const char *value = std::getenv("CVS2_VU1_NATIVE");
        enabled = value ? std::atoi(value) != 0 : 1;
    }
    return enabled != 0;
}
void vu1_native_set_enabled(bool on) { enabled = on ? 1 : 0; }
void vu1_native_state_replaced() { stock_needs_sync = true; stock_in_flight = false; }

void vu1_run(PS2Runtime &rt, bool resume, uint32_t pc, uint32_t top, uint32_t itop) {
    if (vu1_native_enabled() && run_native(rt, resume, pc, top, itop)) return;
    run_stock(rt, resume, pc, top, itop);
}

void vu1_native_install(PS2Runtime &rt) {
    if (!vu1_native_enabled()) return;
    PS2Runtime *r = &rt;
    auto callback = [r](bool resume, uint32_t pc, uint32_t top, uint32_t itop) {
        R5900Context *ctx = r->eeScheduler().currentContext();
        if (!ctx) ctx = &fallback_context;
        VU1State &s = r->vu1().state();
        s.dBitEnabled = (ctx->vu0_fbrst & (1u << 10)) != 0u;
        s.tBitEnabled = (ctx->vu0_fbrst & (1u << 11)) != 0u;
        vu1_run(*r, resume, pc, top, itop);
        ctx->vu0_vpu_stat = (ctx->vu0_vpu_stat & ~0x0600u) | (s.stoppedByD ? 0x0200u : 0u) | (s.stoppedByT ? 0x0400u : 0u);
    };
    rt.memory().setVu1MscalCallback([callback](uint32_t pc, uint32_t top, uint32_t itop) { callback(false, pc, top, itop); });
    rt.memory().setVu1MscntCallback([callback](uint32_t top, uint32_t itop) { callback(true, 0, top, itop); });
    std::fprintf(stderr, "[vu1] native microprograms: %d (CVS2_VU1_NATIVE=0 runs the stock core only)\n", kProgramCount);
}

void vu1_native_report() {
    if (!stats.native && !stats.stock) return;
    std::fprintf(stderr, "[vu1] executions: %llu native, %llu stock (%llu unknown image, %llu unknown entry), %llu pairs, %llu kicks, %llu escapes, %llu kick-guard aborts\n",
                 (unsigned long long)stats.native, (unsigned long long)stats.stock, (unsigned long long)stats.stock_unknown,
                 (unsigned long long)stats.stock_entry, (unsigned long long)stats.pairs, (unsigned long long)stats.kicks,
                 (unsigned long long)stats.escapes, (unsigned long long)stats.aborts);
    for (int i = 0; i < kProgramCount && i < 64; ++i)
        if (per_program[i][0] || per_program[i][1])
            std::fprintf(stderr, "[vu1]   %s: %llu runs, %llu resumes\n", kPrograms[i].name,
                         (unsigned long long)per_program[i][0], (unsigned long long)per_program[i][1]);
}
}  // namespace cvs2::recomp
