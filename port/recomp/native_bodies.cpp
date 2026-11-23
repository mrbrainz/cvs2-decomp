// P85: native matched bodies bound over recompiled ones (recomp hybrid, pointer-safe subset).
//
// tools/recomp_native_bodies.py selects leaf matched bodies that touch guest memory only through pointer
// arguments, compiles their C against guest-layout headers and writes native_bodies_table.inc (this file is
// compiled with -I to that directory; without it the table is empty). Each entry's C wrapper takes guest RAM and
// the a0..a3 words and maps pointer arguments to rdram + address.
//
// CVS2_NATIVE_BODIES=1 binds every entry with replaceFunction (after the generated registration and the HLE
// overrides). A call whose pointer argument is null or outside the 32 MB RAM goes to the recompiled body.
// CVS2_NATIVE_CHECK=<n> (implies binding): the first n RAM calls of each body run the recompiled body on guest RAM
// and the native body on a copy taken before the call, then compare all RAM (except the callee's stack window
// below $sp) and v0; the recompiled result is kept for those calls. Differences go to stderr; a summary is printed
// by native_bodies_report().
#include "override_abi.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <array>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {
struct NativeBody {
    uint32_t addr;
    const char *name;
    int has_ret;
    unsigned nargs, ptrmask;
    unsigned long long (*fn)(unsigned char *, const unsigned int *);
};
#if __has_include("native_bodies_table.inc")
#include "native_bodies_table.inc"
#else
static const NativeBody kNative[1] = {{0u, "", 0, 0, 0u, nullptr}};
static constexpr unsigned kNativeCount = 0;
#endif

struct State { PS2Runtime::RecompiledFunction original = nullptr; unsigned long native = 0, fallback = 0, checked = 0, diffs = 0; };
State g_state[kNativeCount ? kNativeCount : 1];
unsigned long g_check = 0;
std::vector<uint8_t> g_shadow;

bool ram_pointer(uint32_t a) {
    uint32_t p = a;
    if ((a & 0xe0000000u) == 0x80000000u || (a & 0xe0000000u) == 0xa0000000u) p &= 0x1fffffffu;
    return a && p < cvs2::recomp::ram_size;
}

void run(unsigned i, uint8_t *ram, R5900Context *c, PS2Runtime *rt) {
    const NativeBody &b = kNative[i];
    State &s = g_state[i];
    unsigned int a[4];
    for (unsigned k = 0; k < 4; ++k) a[k] = cvs2::recomp::word(*c, 4 + k);
    for (unsigned k = 0; k < b.nargs; ++k)
        if ((b.ptrmask >> k & 1) && !ram_pointer(a[k])) { ++s.fallback; return s.original(ram, c, rt); }
    if (s.checked < g_check) {
        ++s.checked;
        const uint32_t sp = cvs2::recomp::word(*c, 29) & 0x1fffffffu;
        g_shadow.assign(ram, ram + cvs2::recomp::ram_size);
        s.original(ram, c, rt);
        const unsigned long long got = b.fn(g_shadow.data(), a);
        bool same = !b.has_ret || static_cast<uint32_t>(got) == cvs2::recomp::word(*c, 2);
        uint32_t first = 0, count = 0;
        const uint32_t lo = sp > 0x1000 ? sp - 0x1000 : 0;  // the recompiled body's own frame
        for (uint32_t p = 0; p < cvs2::recomp::ram_size; p += 8) {
            if (p + 8 > lo && p < sp) continue;
            if (std::memcmp(ram + p, g_shadow.data() + p, 8)) { if (!count++) first = p; }
        }
        if (!same || count) {
            ++s.diffs;
            std::fprintf(stderr, "[native] DIFF %s call %lu: v0 %s, %u RAM words differ (first 0x%x) a0..a3 %08x %08x %08x %08x\n",
                         b.name, s.checked, same ? "same" : "differs", count, first, a[0], a[1], a[2], a[3]);
        }
        return;
    }
    ++s.native;
    const unsigned long long r = b.fn(ram, a);
    if (b.has_ret) cvs2::recomp::result(*c, static_cast<uint32_t>(r));
    else c->pc = cvs2::recomp::word(*c, 31);
}

template <unsigned I> void thunk(uint8_t *ram, R5900Context *c, PS2Runtime *rt) { run(I, ram, c, rt); }
template <unsigned... I> constexpr auto thunks(std::integer_sequence<unsigned, I...>) {
    return std::array<PS2Runtime::RecompiledFunction, sizeof...(I)>{thunk<I>...};
}
}  // namespace

// Returns the number of bodies bound (0 when CVS2_NATIVE_BODIES/CVS2_NATIVE_CHECK are unset).
int install_native_bodies(PS2Runtime &rt) {
    const char *on = std::getenv("CVS2_NATIVE_BODIES");
    if (const char *n = std::getenv("CVS2_NATIVE_CHECK")) g_check = std::strtoul(n, nullptr, 0);
    if (!(on && *on && *on != '0') && !g_check) return 0;
    static const auto table = thunks(std::make_integer_sequence<unsigned, kNativeCount>{});
    int bound = 0;
    for (unsigned i = 0; i < kNativeCount; ++i) {
        g_state[i].original = rt.lookupFunction(kNative[i].addr);
        if (!g_state[i].original) { std::fprintf(stderr, "[native] %s 0x%x has no recompiled body: not bound\n", kNative[i].name, kNative[i].addr); continue; }
        if (!rt.replaceFunction(kNative[i].addr, table[i])) throw std::runtime_error("native body bind rejected");
        ++bound;
    }
    std::fprintf(stderr, "[native] bound %d of %u native bodies (P85), shadow check %lu calls each\n", bound, kNativeCount, g_check);
    return bound;
}

void native_bodies_report() {
    unsigned long diffs = 0, reached = 0;
    for (unsigned i = 0; i < kNativeCount; ++i) {
        const State &s = g_state[i];
        if (!s.original) continue;
        if (s.native + s.checked + s.fallback) ++reached;
        diffs += s.diffs;
        std::fprintf(stderr, "[native] %-22s native %lu checked %lu fallback %lu diffs %lu\n", kNative[i].name, s.native,
                     s.checked, s.fallback, s.diffs);
    }
    std::fprintf(stderr, "[native] summary: %lu bodies reached, %lu shadow differences\n", reached, diffs);
}
