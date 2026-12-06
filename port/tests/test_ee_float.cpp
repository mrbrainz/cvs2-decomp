// P156/P202: include/ee_float.h (explicit, round-to-nearest host) against the EE FPU reference frozen in
// tests/ee_float_ref.txt (the recomp's operations over PS2Recomp's runtime macros under host rounding toward zero,
// recorded before the recomp was removed): every edge pair bit for bit, and per operation an FNV-1a hash over
// 3,000,000 random rounds (sqrt NaNs compared as NaN only). Built by tools/test_ee_float.py; no other headers.
// The MWCC helpers fptosi/fptoui run as guest code, so they have fixed cases.
#include "ee_float.h"
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static uint32_t bits(float f) { return std::bit_cast<uint32_t>(f); }
static float flt(uint32_t u) { return std::bit_cast<float>(u); }

static uint64_t state = 0x9E3779B97F4A7C15ull;
static uint32_t rnd() { state ^= state << 13; state ^= state >> 7; state ^= state << 17; return uint32_t(state >> 16); }

// random bits, with exponents often near each other or at the ends of the range
static uint32_t operand(uint32_t other)
{
    uint32_t u = rnd();
    const uint32_t kind = rnd() % 8;
    if (kind == 0) u &= 0x807FFFFFu;                                       // exponent 0
    if (kind == 1) u |= 0x7F800000u;                                       // exponent 255
    if (kind == 2) u = (u & 0x807FFFFFu) | ((1 + rnd() % 3) << 23);        // tiny
    if (kind == 3) u = (u & 0x807FFFFFu) | ((252 + rnd() % 3) << 23);      // huge
    if (kind == 4) u = (u & 0x807FFFFFu) | (((((other >> 23) & 0xFF) + rnd() % 53 - 26) & 0xFF) << 23);
    if (kind == 5) u = other ^ (rnd() % 4) ^ (rnd() & 0x80000000u);        // cancellation
    if (kind == 6) u &= 0xFFFFF000u;                                       // exact results
    return u;
}

static const uint32_t EDGES[] = {
    0x00000000, 0x80000000, 0x00000001, 0x007FFFFF, 0x00800000, 0x80800000, 0x00800001, 0x01000000, 0x33800000,
    0x34000000, 0x3F000000, 0x3F7FFFFF, 0x3F800000, 0xBF800000, 0x3F800001, 0x40400000, 0x4B000000, 0x4EFFFFFF,
    0x4F000000, 0xCF000000, 0x4F7FFFFF, 0x4F800000, 0x7F000000, 0x7F7FFFFF, 0xFF7FFFFF, 0x7F800000, 0xFF800000,
    0x7F800001, 0x7FC00000, 0x7FFFFFFF, 0xFFFFFFFF};

enum Op { ADD, SUB, MUL, DIV, SQRT, I2F, U2F, CVTW, OPS };
static const char *NAMES[OPS] = {"add", "sub", "mul", "div", "sqrt", "int->float", "uint->float", "cvt.w.s"};

__attribute__((noinline)) static uint32_t ours(Op op, uint32_t a, uint32_t b)
{
    volatile float x = flt(a), y = flt(b);
    volatile uint32_t n = a;
    switch (op) {
    case ADD: return bits(eef_fadd(x, y));
    case SUB: return bits(eef_fsub(x, y));
    case MUL: return bits(eef_fmul(x, y));
    case DIV: return bits(eef_fdiv(x, y));
    case SQRT: return bits(eef_fsqrt(x));
    case I2F: return bits(eef_i2f(int32_t(n)));
    case U2F: return bits(eef_u2f(n));
    default: return uint32_t(eef_cvt_w_s(x));
    }
}

static int bad = 0;
static long long count = 0;

// sqrt of a negative or exponent-255 value is a host NaN: the reference keeps only NaN-ness (0x7FFFFFFF)
static uint32_t norm(Op op, uint32_t w) { return op == SQRT && (w & 0x7FFFFFFF) > 0x7F800000 ? 0x7FFFFFFFu : w; }

static void expect(const char *what, uint32_t got, uint32_t want)
{
    ++count;
    if (got != want && bad++ < 20) std::printf("%s: %08x, want %08x\n", what, got, want);
}

int main(int argc, char **argv)
{
    FILE *f = std::fopen(argc > 1 ? argv[1] : "ee_float_ref.txt", "r");
    if (!f) { std::perror("ee_float_ref.txt"); return 2; }
    char line[256];
    long long rounds = 0;
    int edges = 0;
    while (std::fgets(line, sizeof line, f) && line[0] == '#') {}
    if (std::sscanf(line, "edges %d", &edges) != 1 || edges != int(sizeof EDGES / sizeof EDGES[0])) {
        std::printf("bad reference header: %s", line); return 2;
    }
    for (uint32_t a : EDGES)
        for (uint32_t b : EDGES)
            for (int op = 0; op < OPS; ++op) {
                unsigned want;
                if (std::fscanf(f, "%x", &want) != 1) { std::printf("reference too short\n"); return 2; }
                const uint32_t got = norm(Op(op), ours(Op(op), a, b));
                ++count;
                if (got != want && bad++ < 20)
                    std::printf("%s %08x %08x: ee_float %08x, reference %08x\n", NAMES[op], a, b, got, want);
            }
    if (std::fscanf(f, " random %lld", &rounds) != 1) { std::printf("no random section\n"); return 2; }
    uint64_t h[OPS];
    for (int op = 0; op < OPS; ++op) h[op] = 0xCBF29CE484222325ull;
    for (long long i = 0; i < rounds; ++i) {
        const uint32_t a = operand(rnd()), b = operand(a);
        for (int op = 0; op < OPS; ++op) {
            const uint32_t w = norm(Op(op), ours(Op(op), a, b));
            for (int k = 0; k < 4; ++k) { h[op] ^= (w >> (8 * k)) & 0xFF; h[op] *= 0x100000001B3ull; }
        }
    }
    for (int op = 0; op < OPS; ++op) {
        char name[32]; unsigned long long want; long long n;
        if (std::fscanf(f, "%31s %llx %lld", name, &want, &n) != 3 || std::strcmp(name, NAMES[op]) || n != rounds) {
            std::printf("bad random line for %s\n", NAMES[op]); return 2;
        }
        count += rounds;
        if (h[op] != want && bad++ < 20)
            std::printf("%s: %lld random rounds hash %016llx, reference %016llx\n", NAMES[op], rounds,
                        (unsigned long long)h[op], want);
    }
    std::fclose(f);
    // asm of fptosi/fptoui (TU fpcmp)
    static const uint32_t F[][3] = {  // input, fptosi, fptoui
        {0x00000000, 0, 0},          {0x80000000, 0, 0},          {0x007FFFFF, 0, 0},
        {0x3F7FFFFF, 0, 0},          {0x3FC00000, 1, 1},          {0xBFC00000, 0xFFFFFFFF, 0},
        {0x4EFFFFFF, 0x7FFFFF80, 0x7FFFFF80},                     {0x4F000000, 0x7FFFFFFF, 0x80000000},
        {0xCF000000, 0x80000000, 0}, {0x4F7FFFFF, 0x7FFFFFFF, 0xFFFFFF00},
        {0x4F800000, 0x7FFFFFFF, 0xFFFFFFFF},                     {0x7F800000, 0x7FFFFFFF, 0xFFFFFFFF},
        {0xFF800000, 0x80000000, 0}, {0x7FC00000, 0, 0},          {0xFFFFFFFF, 0, 0}};
    for (const auto &c : F) {
        expect("fptosi", uint32_t(eef_fptosi(flt(c[0]))), c[1]);
        expect("fptoui", eef_fptoui(flt(c[0])), c[2]);
    }
    std::printf("test_ee_float: %lld comparisons, %d bad\n", count, bad);
    return bad ? 1 : 0;
}
