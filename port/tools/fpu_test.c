/* P156: the recomp's FPU cases (recomp/fpu_cases.txt, PCSX2 values) against the wasm32 build's float code:
   the flib math of shims/host_math.c over the game's newlib (tools/wasm_libm.sh), all with the EE float
   operations. Same file format and output as the recomp's CVS2_FPU_TEST (recomp/init_thunks.cpp), so the two
   can also be diffed on cases without an expected value. Built and run by `make fputest`.
   Usage: fpu_test CASES   ("w ADDR VALUE" writes a fog_w word, "m ADDR EXPECT" checks a fog result,
   "ADDR F12 F13 [EXPECT]" calls the function at the guest address ADDR; hex) */
#include <stdio.h>
#include <string.h>

float flArcTan(float x);
float flCos(float x);
float flPow(float x, float y);
float flSin(float x);
float flSqrt(float x);
float flTan(float x);

/* HUGE_VAL for wf_pow.c; asm-side data in the boot slice */
const double __infinity[1] = {__builtin_huge_val()};

static int fog_w[4]; /* 0x49D150: enable byte, m | e << 4, colour, end (float) */
static float fog_start, fog_end;

/* The arithmetic of fog_enable_set 0x13FB10 (still asm in src/fog.c), in its operation order; the function's
   flSetRenderState calls are left out. */
static void fog_enable_set(void) {
    if (*(signed char *)fog_w) {
        float scale = flPow(2.0f, (float)(fog_w[1] >> 4));
        float end = *(float *)&fog_w[3];
        float m = (float)((fog_w[1] & 0xF) + 16);
        fog_start = end / (m * scale / 16.0f);
        fog_end = end;
    }
}

static float value(unsigned bits) {
    float f;
    memcpy(&f, &bits, 4);
    return f;
}

static unsigned bits_of(float f) {
    unsigned b;
    memcpy(&b, &f, 4);
    return b;
}

static int call(unsigned addr, float a, float b, float *out) {
    switch (addr) {
    case 0x125C20: *out = flArcTan(a); return 1;
    case 0x125C30: *out = flCos(a); return 1;
    case 0x125C90: *out = flPow(a, b); return 1;
    case 0x125CB0: *out = flSin(a); return 1;
    case 0x125CC0: *out = flSqrt(a); return 1;
    case 0x125CF0: *out = flTan(a); return 1;
    case 0x13FB10: fog_enable_set(); *out = 0; return 1;
    }
    return 0;
}

int main(int argc, char **argv) {
    char line[256];
    int n = 0, bad = 0;
    FILE *in = argc > 1 ? fopen(argv[1], "r") : NULL;
    if (!in) {
        perror(argc > 1 ? argv[1] : "usage: fpu_test CASES");
        return 2;
    }
    while (fgets(line, sizeof line, in)) {
        unsigned addr, a, b, want, got;
        float out;
        int k;
        if (sscanf(line, "w %x %x", &addr, &want) == 2) {
            if (addr - 0x49D150 >= sizeof fog_w) {
                printf("w %08x outside fog_w\n", addr);
                bad++;
            } else
                fog_w[(addr - 0x49D150) / 4] = (int)want;
            continue;
        }
        if (sscanf(line, "m %x %x", &addr, &want) == 2) { /* the recomp's addresses: fog_enable_set's spills */
            got = addr == 0x1FFEFF8 ? bits_of(fog_start) : addr == 0x1FFEFFC ? bits_of(fog_end) : 0;
            n++;
            bad += got != want;
            printf("m %08x -> %08x%s\n", addr, got, got == want ? " ok" : " MISMATCH");
            continue;
        }
        k = sscanf(line, "%x %x %x %x", &addr, &a, &b, &want);
        if (k < 3) continue;
        if (!call(addr, value(a), value(b), &out)) {
            printf("%08x missing\n", addr);
            bad++;
            continue;
        }
        got = bits_of(out);
        n++;
        bad += k > 3 && got != want;
        printf("%08x %08x %08x -> %08x%s\n", addr, a, b, got, k < 4 ? "" : got == want ? " ok" : " MISMATCH");
    }
    fclose(in);
    printf("fpu_test: %d cases, %d bad\n", n, bad);
    return bad ? 1 : 0;
}
