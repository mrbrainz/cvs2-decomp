/* P188: shims/host_wasm.c against the C compiler. tests/wasm_fixture.c is compiled into this test and, as a wasm
 * side module (argv[1], built by tools/rules_module.py), run by the interpreter over a host buffer; every export
 * must return the same values and leave the same host data. Usage: test_host_wasm FIXTURE.wasm */
#include "port_wasm.h"
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- the native side of the fixture ---- */
int host_data[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
static int host_fn_impl(int x) { return x * 5 - 1; }
int (*host_fn)(int) = host_fn_impl;
int host_mix(int a, int b) { return a * 31 + b; }
int fx_reenter(int a);
int host_reenter(int x) { return fx_reenter(x) * 2; }
#include "wasm_fixture.c"

/* ---- the wasm side ---- */
#define MEM (4u << 20)
static uint8_t *mem;
static uint32_t brk_at = 4096, w_data, w_fnslot;
static PwModule *mod;
static int f_reenter = -1;
static jmp_buf trapped;
static const char *trap_why;

static uint32_t h_size(void *ud) { (void)ud; return MEM; }
static uint32_t h_alloc(void *ud, uint32_t size, uint32_t align) {
    uint32_t at = (brk_at + align - 1) & ~(align - 1);
    (void)ud;
    if (at + size > MEM) return 0;
    brk_at = at + size;
    memset(mem + at, 0, size);
    return at;
}
static int h_func(void *ud, const char *module, const char *name, const PwType *t) {
    (void)ud;
    if (strcmp(module, "env")) return -1;
    if (!strcmp(name, "host_mix") && t->nparams == 2) return 0;
    if (!strcmp(name, "host_reenter") && t->nparams == 1) return 1;
    return -1;
}
static PwVal h_call(void *ud, int handle, const PwType *t, const PwVal *a) {
    (void)ud; (void)t;
    if (handle == 0) return (uint32_t)host_mix((int)(uint32_t)a[0], (int)(uint32_t)a[1]);
    { PwVal x = a[0]; return (uint32_t)((int)(uint32_t)pw_call(mod, f_reenter, &x) * 2); }
}
static int h_global(void *ud, const char *module, const char *name, uint32_t *out) {
    (void)ud;
    if (!strcmp(module, "GOT.mem") && !strcmp(name, "host_data")) { *out = w_data; return 1; }
    if (!strcmp(module, "GOT.mem") && !strcmp(name, "host_fn")) { *out = w_fnslot; return 1; }
    return 0;
}
static PwVal h_call_index(void *ud, uint32_t index, const PwType *t, const PwVal *a) {
    (void)ud;
    if (index != 5 || t->nparams != 1) { trap_why = "bad host index"; longjmp(trapped, 1); }
    return (uint32_t)host_fn_impl((int)(uint32_t)a[0]);
}
static void h_trap(void *ud, const char *why) { (void)ud; trap_why = why; longjmp(trapped, 1); }

static unsigned char *slurp(const char *path, size_t *len) {
    FILE *f = fopen(path, "rb");
    unsigned char *b;
    long n;
    if (!f) return 0;
    fseek(f, 0, SEEK_END); n = ftell(f); fseek(f, 0, SEEK_SET);
    b = malloc((size_t)n);
    if (b && fread(b, 1, (size_t)n, f) != (size_t)n) { free(b); b = 0; }
    fclose(f);
    *len = (size_t)n;
    return b;
}

typedef int (*Native)(int);
static const struct { const char *name; Native fn; } cases[] = {
    {"fx_arith", fx_arith}, {"fx_i64", fx_i64}, {"fx_float", fx_float}, {"fx_switch", fx_switch},
    {"fx_recurse", fx_recurse}, {"fx_stack", fx_stack}, {"fx_data", fx_data}, {"fx_host", fx_host},
    {"fx_indirect", fx_indirect}, {"fx_reenter", fx_reenter}, {"fx_select", fx_select},
};
static const int inputs[] = { 0, 1, 2, 3, 7, 13, 64, 100, 255, 1000, -1, -7, -128, 123456, -99999, 0x7FFFFFFF, (int)0x80000000 };

int main(int argc, char **argv) {
    PwHost host;
    unsigned char *bytes;
    size_t len;
    char err[200];
    unsigned c, i, n = 0, bad = 0;

    if (argc < 2 || !(bytes = slurp(argv[1], &len))) { fprintf(stderr, "usage: test_host_wasm FIXTURE.wasm\n"); return 2; }
    mem = calloc(1, MEM);
    w_data = h_alloc(0, sizeof host_data, 4);
    memcpy(mem + w_data, host_data, sizeof host_data);
    w_fnslot = h_alloc(0, 4, 4);
    mem[w_fnslot] = 5;   /* host_fn holds host table index 5 */
    memset(&host, 0, sizeof host);
    host.mem_base = (uintptr_t)mem;
    host.mem_size = h_size; host.alloc = h_alloc; host.func = h_func; host.call = h_call;
    host.global = h_global; host.call_index = h_call_index; host.trap = h_trap;
    if (setjmp(trapped)) { printf("test_host_wasm: FAIL: trap while loading: %s\n", trap_why); return 1; }
    if (!(mod = pw_load(bytes, len, &host, 64 * 1024, err, sizeof err))) { printf("test_host_wasm: FAIL: %s\n", err); return 1; }
    f_reenter = pw_export(mod, "fx_reenter", 0);
    for (c = 0; c < sizeof cases / sizeof *cases; c++) {
        PwType t;
        int f = pw_export(mod, cases[c].name, &t);
        if (f < 0 || t.nparams != 1 || t.params[0] != PW_I32 || t.nresults != 1) {
            printf("test_host_wasm: FAIL: export %s missing or mistyped\n", cases[c].name);
            return 1;
        }
        for (i = 0; i < sizeof inputs / sizeof *inputs; i++) {
            int a = inputs[i], want, got;
            PwVal arg = (uint32_t)a;
            if (!strcmp(cases[c].name, "fx_reenter") && (a < 0 || a > 40)) continue;
            want = cases[c].fn(a);
            if (setjmp(trapped)) { printf("  %s(%d): trap: %s\n", cases[c].name, a, trap_why); bad++; continue; }
            got = (int)(uint32_t)pw_call(mod, f, &arg);
            n++;
            if (got != want) { printf("  %s(%d): wasm %d, native %d\n", cases[c].name, a, got, want); bad++; }
        }
    }
    if (memcmp(mem + w_data, host_data, sizeof host_data)) { printf("  host data differs\n"); bad++; }
    {   /* traps are reported with their reason */
        static const struct { const char *fn; int arg; const char *why; } traps[] = {
            {"fx_div", 0, "integer divide by zero"}, {"fx_peek", (int)(MEM - 2), "memory access out of bounds"}};
        for (c = 0; c < 2; c++) {
            int f = pw_export(mod, traps[c].fn, 0);
            PwVal arg = (uint32_t)traps[c].arg;
            trap_why = 0;
            if (f < 0) { printf("  export %s missing\n", traps[c].fn); bad++; continue; }
            if (!setjmp(trapped)) { pw_call(mod, f, &arg); printf("  %s: no trap\n", traps[c].fn); bad++; continue; }
            if (!trap_why || strcmp(trap_why, traps[c].why)) { printf("  %s: trap %s\n", traps[c].fn, trap_why); bad++; }
            n++;
        }
    }
    pw_free(mod);
    printf("test_host_wasm: %u calls, %u differ%s\n", n, bad, bad ? ": FAIL" : "");
    return bad != 0;
}
