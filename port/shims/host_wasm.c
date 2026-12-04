/* P188: WebAssembly interpreter for gameplay rule modules (port_wasm.h, docs/plugins.md "Rule modules").
 * Executes the bytecode in place; block/loop/if targets are found once per function at load time. */

#include "port_wasm.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VSTACK  (256 * 1024)   /* value stack entries (locals and operands of every live frame) */
#define LSTACK  (16 * 1024)    /* control labels of every live frame */
#define MAXDEPTH 512           /* nested calls inside the module */

typedef struct {
    uint32_t type;
    int import;                /* host handle, or -1 for a defined function */
    const uint8_t *code, *end; /* body after the local declarations */
    uint32_t nlocals;          /* declared locals (params not counted) */
    uint32_t *jump;            /* per code byte: end of the block/if opened there, end of the if an else closes */
    uint32_t *elsep;           /* per code byte: else of the if opened there (0 = none) */
} PwFunc;

typedef struct { PwVal v; uint8_t type, mut; } PwGlobal;
typedef struct { char *name; uint8_t kind; uint32_t index; } PwExport;
typedef struct { const uint8_t *bytes; uint32_t len; int dropped; } PwData;

typedef struct {
    const uint8_t *cont;       /* where a branch to it continues */
    uint32_t height;           /* value stack height (entries) the label's values land at */
    uint8_t arity, loop, func;
} PwLabel;

struct PwModule {
    PwHost host;
    uint8_t *bytes;
    PwType *types; uint32_t ntypes;
    PwFunc *funcs; uint32_t nfuncs, nimports;
    PwGlobal *globals; uint32_t nglobals;
    uint32_t *table; uint32_t tsize;   /* function index + 1, 0 = null */
    PwExport *exports; uint32_t nexports;
    PwData *data; uint32_t ndata;
    uint32_t memory_base, mem_size, mem_size_cache;
    PwVal *vs, *top;
    PwLabel *ls; uint32_t ltop;
    uint32_t depth;
};

/* ---------------- traps and memory ---------------- */
static void trap(PwModule *m, const char *why) {
    m->host.trap(m->host.ud, why);
    abort();   /* the host's trap must not return */
}

static void *ea(PwModule *m, PwVal addr, uint32_t off, uint32_t n) {
    uint64_t a = (uint64_t)(uint32_t)addr + off;
    if (a + n > m->mem_size_cache) {
        m->mem_size_cache = m->host.mem_size(m->host.ud);
        if (a + n > m->mem_size_cache) trap(m, "memory access out of bounds");
    }
    return (void *)(m->host.mem_base + (uintptr_t)a);
}

/* ---------------- LEB128 and reader ---------------- */
typedef struct { const uint8_t *p, *end; int err; } Rd;

static uint32_t rd_u32(Rd *r) {
    uint32_t v = 0; int s = 0;
    while (r->p < r->end) {
        uint8_t b = *r->p++;
        if (s < 32) v |= (uint32_t)(b & 127) << s;
        s += 7;
        if (!(b & 128)) return v;
    }
    r->err = 1;
    return 0;
}
static int64_t rd_s64(Rd *r) {
    uint64_t v = 0; int s = 0; uint8_t b = 0;
    while (r->p < r->end) {
        b = *r->p++;
        if (s < 64) v |= (uint64_t)(b & 127) << s;
        s += 7;
        if (!(b & 128)) break;
    }
    if (r->p > r->end || (b & 128)) { r->err = 1; return 0; }
    if (s < 64 && (b & 64)) v |= ~(uint64_t)0 << s;
    return (int64_t)v;
}
static int32_t rd_s32(Rd *r) { return (int32_t)rd_s64(r); }
static uint8_t rd_byte(Rd *r) { if (r->p >= r->end) { r->err = 1; return 0; } return *r->p++; }

/* Fast in-code readers (code was validated by the scan at load). */
static uint32_t leb_u(const uint8_t **pp) {
    const uint8_t *p = *pp; uint32_t v = 0; int s = 0; uint8_t b;
    do { b = *p++; if (s < 32) v |= (uint32_t)(b & 127) << s; s += 7; } while (b & 128);
    *pp = p;
    return v;
}
static int64_t leb_s64(const uint8_t **pp) {
    const uint8_t *p = *pp; uint64_t v = 0; int s = 0; uint8_t b;
    do { b = *p++; if (s < 64) v |= (uint64_t)(b & 127) << s; s += 7; } while (b & 128);
    if (s < 64 && (b & 64)) v |= ~(uint64_t)0 << s;
    *pp = p;
    return (int64_t)v;
}

/* ---------------- value helpers ---------------- */
static float f32of(PwVal v) { uint32_t u = (uint32_t)v; float f; memcpy(&f, &u, 4); return f; }
static double f64of(PwVal v) { double d; memcpy(&d, &v, 8); return d; }
static PwVal vf32(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static PwVal vf64(double d) { PwVal v; memcpy(&v, &d, 8); return v; }
#define VI32(x) ((PwVal)(uint32_t)(x))

static float fmin32(float a, float b) { if (a != a || b != b) return a + b; if (a == b) return signbit(a) ? a : b; return a < b ? a : b; }
static float fmax32(float a, float b) { if (a != a || b != b) return a + b; if (a == b) return signbit(a) ? b : a; return a > b ? a : b; }
static double fmin64(double a, double b) { if (a != a || b != b) return a + b; if (a == b) return signbit(a) ? a : b; return a < b ? a : b; }
static double fmax64(double a, double b) { if (a != a || b != b) return a + b; if (a == b) return signbit(a) ? b : a; return a > b ? a : b; }

static int types_equal(const PwType *a, const PwType *b) {
    return a->nparams == b->nparams && a->nresults == b->nresults && !memcmp(a->params, b->params, a->nparams)
           && (!a->nresults || a->result == b->result);
}

/* ---------------- block types ---------------- */
static void block_type(PwModule *m, const uint8_t **pp, uint8_t *np, uint8_t *nr) {
    const uint8_t *p = *pp;
    if (*p == 0x40) { *np = 0; *nr = 0; *pp = p + 1; return; }
    if (*p >= 0x7C && *p <= 0x7F) { *np = 0; *nr = 1; *pp = p + 1; return; }
    {
        uint32_t t = (uint32_t)leb_s64(pp);
        *np = m->types[t].nparams;
        *nr = m->types[t].nresults;
    }
}

/* ---------------- load-time scan: immediates and block structure ---------------- */
static int skip_blocktype(Rd *r, uint32_t ntypes) {
    if (r->p >= r->end) return 0;
    if (*r->p == 0x40 || (*r->p >= 0x7C && *r->p <= 0x7F)) { r->p++; return 1; }
    { int64_t t = rd_s64(r); return !r->err && t >= 0 && (uint64_t)t < ntypes; }
}

static const char *scan_function(PwModule *m, PwFunc *f) {
    Rd r = { f->code, f->end, 0 };
    uint32_t n = (uint32_t)(f->end - f->code), sp = 0;
    uint32_t *stack = malloc(sizeof(uint32_t) * (n + 1));
    if (!stack || !(f->jump = calloc(n + 1, 4)) || !(f->elsep = calloc(n + 1, 4))) { free(stack); return "out of memory"; }
    while (r.p < r.end && !r.err) {
        uint32_t at = (uint32_t)(r.p - f->code);
        uint8_t op = rd_byte(&r);
        switch (op) {
        case 0x02: case 0x03: case 0x04:
            if (!skip_blocktype(&r, m->ntypes)) { free(stack); return "bad block type"; }
            stack[sp++] = at;
            break;
        case 0x05:
            if (!sp || f->code[stack[sp - 1]] != 0x04) { free(stack); return "else without if"; }
            f->elsep[stack[sp - 1]] = at;
            break;
        case 0x0B:
            if (sp) {
                uint32_t open = stack[--sp];
                f->jump[open] = at;
                if (f->elsep[open]) f->jump[f->elsep[open]] = at;
            } else if (r.p != r.end) { free(stack); return "end before the end of the function"; }
            break;
        case 0x0C: case 0x0D: case 0x10: case 0x20: case 0x21: case 0x22: case 0x23: case 0x24:
        case 0x25: case 0x26: case 0xD2:
            rd_u32(&r); break;
        case 0x0E: { uint32_t k = rd_u32(&r), i; for (i = 0; i <= k && !r.err; i++) rd_u32(&r); break; }
        case 0x11: rd_u32(&r); rd_u32(&r); break;
        case 0x1C: { uint32_t k = rd_u32(&r), i; for (i = 0; i < k; i++) rd_byte(&r); break; }
        case 0x3F: case 0x40: rd_byte(&r); break;
        case 0x41: rd_s32(&r); break;
        case 0x42: rd_s64(&r); break;
        case 0x43: if (r.end - r.p < 4) r.err = 1; else r.p += 4; break;
        case 0x44: if (r.end - r.p < 8) r.err = 1; else r.p += 8; break;
        case 0xD0: rd_byte(&r); break;
        case 0xFC: {
            uint32_t sub = rd_u32(&r);
            if (sub <= 7) break;
            if (sub == 8) { rd_u32(&r); rd_byte(&r); break; }
            if (sub == 9) { rd_u32(&r); break; }
            if (sub == 10) { rd_byte(&r); rd_byte(&r); break; }
            if (sub == 11) { rd_byte(&r); break; }
            free(stack);
            return "unsupported 0xFC instruction";
        }
        default:
            if (op >= 0x28 && op <= 0x3E) { rd_u32(&r); rd_u32(&r); break; }
            if (op == 0x00 || op == 0x01 || op == 0x0F || op == 0x1A || op == 0x1B || (op >= 0x45 && op <= 0xC4) || op == 0xD1)
                break;
            free(stack);
            return "unsupported instruction";
        }
    }
    free(stack);
    if (r.err || sp) return "truncated function body";
    return 0;
}

/* ---------------- execution ---------------- */
static void exec(PwModule *m, uint32_t fi, PwVal *fp);

static PwVal call_host(PwModule *m, int handle, const PwType *t, PwVal *args) {
    PwVal a[PW_MAX_PARAMS];
    memcpy(a, args, sizeof(PwVal) * t->nparams);
    m->top = args + t->nparams;
    return m->host.call(m->host.ud, handle, t, a);
}

/* Calls function fi with its arguments at sp - nparams; returns the new sp (result pushed). */
static PwVal *do_call(PwModule *m, uint32_t fi, PwVal *sp) {
    const PwFunc *f = &m->funcs[fi];
    const PwType *t = &m->types[f->type];
    PwVal *args = sp - t->nparams;
    if (f->import >= 0) {
        PwVal r = call_host(m, f->import, t, args);
        if (t->nresults) { args[0] = r; return args + 1; }
        return args;
    }
    exec(m, fi, args);
    return args + t->nresults;
}

static PwVal *call_index(PwModule *m, uint32_t idx, const PwType *want, PwVal *sp) {
    uint32_t slot = idx - PW_TABLE_BASE;
    if (idx >= PW_TABLE_BASE && slot < m->tsize) {
        uint32_t fi;
        if (!m->table[slot]) trap(m, "indirect call to a null table entry");
        fi = m->table[slot] - 1;
        if (!types_equal(&m->types[m->funcs[fi].type], want)) trap(m, "indirect call type mismatch");
        return do_call(m, fi, sp);
    }
    {
        PwVal *args = sp - want->nparams, a[PW_MAX_PARAMS], r;
        memcpy(a, args, sizeof(PwVal) * want->nparams);
        m->top = sp;
        r = m->host.call_index(m->host.ud, idx, want, a);
        if (want->nresults) { args[0] = r; return args + 1; }
        return args;
    }
}

#define POP()   (*--sp)
#define PUSH(x) (*sp++ = (x))
#define TOP     (sp[-1])
#define I32(v)  ((int32_t)(uint32_t)(v))
#define U32(v)  ((uint32_t)(v))
#define I64(v)  ((int64_t)(v))
#define U64(v)  ((uint64_t)(v))

#define BIN32(expr) do { uint32_t b = U32(POP()), a = U32(TOP); (void)a; (void)b; TOP = VI32(expr); } while (0)
#define BIN64(expr) do { uint64_t b = U64(POP()), a = U64(TOP); (void)a; (void)b; TOP = (PwVal)(expr); } while (0)
#define CMP64(expr) do { uint64_t b = U64(POP()), a = U64(TOP); TOP = VI32(expr); } while (0)
#define F32BIN(expr) do { float b = f32of(POP()), a = f32of(TOP); TOP = vf32(expr); } while (0)
#define F64BIN(expr) do { double b = f64of(POP()), a = f64of(TOP); TOP = vf64(expr); } while (0)
#define F32CMP(expr) do { float b = f32of(POP()), a = f32of(TOP); TOP = VI32(expr); } while (0)
#define F64CMP(expr) do { double b = f64of(POP()), a = f64of(TOP); TOP = VI32(expr); } while (0)

static void exec(PwModule *m, uint32_t fi, PwVal *fp) {
    const PwFunc *f = &m->funcs[fi];
    const PwType *ft = &m->types[f->type];
    const uint8_t *pc = f->code, *base = f->code;
    PwVal *locals = fp, *sp;
    uint32_t lbase = m->ltop, i, depth;
    PwLabel *l;

    if (++m->depth > MAXDEPTH || fp + ft->nparams + f->nlocals + 4096 > m->vs + VSTACK || m->ltop + 64 > LSTACK)
        trap(m, "call stack exhausted");
    for (i = 0; i < f->nlocals; i++) fp[ft->nparams + i] = 0;
    sp = fp + ft->nparams + f->nlocals;
    m->ls[m->ltop].cont = f->end;
    m->ls[m->ltop].height = (uint32_t)(sp - m->vs);
    m->ls[m->ltop].arity = ft->nresults;
    m->ls[m->ltop].loop = 0;
    m->ls[m->ltop].func = 1;
    m->ltop++;

    for (;;) {
        uint32_t at = (uint32_t)(pc - base);
        uint8_t op = *pc++;
        switch (op) {
        case 0x00: trap(m, "unreachable executed"); break;
        case 0x01: break;
        case 0x02: case 0x03: {   /* block, loop */
            uint8_t np, nr;
            PwLabel *l;
            block_type(m, &pc, &np, &nr);
            if (m->ltop >= LSTACK) trap(m, "label stack exhausted");
            l = &m->ls[m->ltop++];
            l->height = (uint32_t)(sp - m->vs) - np;
            l->func = 0;
            if (op == 0x03) { l->loop = 1; l->arity = np; l->cont = pc; }
            else { l->loop = 0; l->arity = nr; l->cont = base + f->jump[at] + 1; }
            break;
        }
        case 0x04: {   /* if */
            uint8_t np, nr;
            uint32_t c = U32(POP());
            block_type(m, &pc, &np, &nr);
            if (!c && !f->elsep[at]) { pc = base + f->jump[at] + 1; break; }
            if (m->ltop >= LSTACK) trap(m, "label stack exhausted");
            {
                PwLabel *l = &m->ls[m->ltop++];
                l->height = (uint32_t)(sp - m->vs) - np;
                l->func = 0; l->loop = 0; l->arity = nr;
                l->cont = base + f->jump[at] + 1;
            }
            if (!c) pc = base + f->elsep[at] + 1;
            break;
        }
        case 0x05:   /* else reached from the then arm: leave the if */
            m->ltop--;
            pc = base + f->jump[at] + 1;
            break;
        case 0x0B:   /* end */
            if (m->ltop - 1 == lbase) goto do_return;
            m->ltop--;
            break;
        case 0x0C: case 0x0D:   /* br, br_if */
            depth = leb_u(&pc);
            if (op == 0x0D && !U32(POP())) break;
            goto branch;
        case 0x0E: {   /* br_table */
            uint32_t n = leb_u(&pc), k = U32(POP()), j;
            depth = 0;
            for (j = 0; j <= n; j++) {
                uint32_t d = leb_u(&pc);
                if (j == (k < n ? k : n)) depth = d;
            }
        }
        branch:
            l = &m->ls[m->ltop - 1 - depth];
            if (l->func) goto do_return;
            {
                PwVal *dst = m->vs + l->height;
                if (l->arity) memmove(dst, sp - l->arity, sizeof(PwVal) * l->arity);
                sp = dst + l->arity;
            }
            pc = l->cont;
            m->ltop = (uint32_t)(l - m->ls) + (l->loop ? 1 : 0);
            break;
        case 0x0F:
        do_return:
            if (ft->nresults) fp[0] = sp[-1];
            m->ltop = lbase;
            m->depth--;
            return;
        case 0x10: sp = do_call(m, leb_u(&pc), sp); break;
        case 0x11: {
            uint32_t t = leb_u(&pc);
            leb_u(&pc);
            {
                uint32_t idx = U32(POP());
                sp = call_index(m, idx, &m->types[t], sp);
            }
            break;
        }
        case 0x1A: sp--; break;
        case 0x1B: case 0x1C: {
            uint32_t c;
            if (op == 0x1C) { uint32_t k = leb_u(&pc); pc += k; }
            c = U32(POP());
            sp--;
            if (!c) sp[-1] = sp[0];
            break;
        }
        case 0x20: PUSH(locals[leb_u(&pc)]); break;
        case 0x21: locals[leb_u(&pc)] = POP(); break;
        case 0x22: locals[leb_u(&pc)] = TOP; break;
        case 0x23: PUSH(m->globals[leb_u(&pc)].v); break;
        case 0x24: m->globals[leb_u(&pc)].v = POP(); break;
        /* loads: align ignored */
#define LOAD(T, conv) do { uint32_t off; leb_u(&pc); off = leb_u(&pc); { T x; memcpy(&x, ea(m, TOP, off, sizeof x), sizeof x); TOP = conv; } } while (0)
        case 0x28: LOAD(uint32_t, (PwVal)x); break;
        case 0x29: LOAD(uint64_t, (PwVal)x); break;
        case 0x2A: LOAD(uint32_t, (PwVal)x); break;
        case 0x2B: LOAD(uint64_t, (PwVal)x); break;
        case 0x2C: LOAD(int8_t, VI32((int32_t)x)); break;
        case 0x2D: LOAD(uint8_t, (PwVal)x); break;
        case 0x2E: LOAD(int16_t, VI32((int32_t)x)); break;
        case 0x2F: LOAD(uint16_t, (PwVal)x); break;
        case 0x30: LOAD(int8_t, (PwVal)(int64_t)x); break;
        case 0x31: LOAD(uint8_t, (PwVal)x); break;
        case 0x32: LOAD(int16_t, (PwVal)(int64_t)x); break;
        case 0x33: LOAD(uint16_t, (PwVal)x); break;
        case 0x34: LOAD(int32_t, (PwVal)(int64_t)x); break;
        case 0x35: LOAD(uint32_t, (PwVal)x); break;
#define STORE(T) do { uint32_t off; PwVal v = POP(), a; leb_u(&pc); off = leb_u(&pc); a = POP(); { T x = (T)v; memcpy(ea(m, a, off, sizeof x), &x, sizeof x); } } while (0)
        case 0x36: STORE(uint32_t); break;
        case 0x37: STORE(uint64_t); break;
        case 0x38: STORE(uint32_t); break;
        case 0x39: STORE(uint64_t); break;
        case 0x3A: STORE(uint8_t); break;
        case 0x3B: STORE(uint16_t); break;
        case 0x3C: STORE(uint8_t); break;
        case 0x3D: STORE(uint16_t); break;
        case 0x3E: STORE(uint32_t); break;
        case 0x3F: pc++; m->mem_size_cache = m->host.mem_size(m->host.ud); PUSH(VI32(m->mem_size_cache / 65536)); break;
        case 0x40: pc++; TOP = VI32(-1); break;   /* memory.grow: the host owns the memory */
        case 0x41: PUSH(VI32((int32_t)leb_s64(&pc))); break;
        case 0x42: PUSH((PwVal)leb_s64(&pc)); break;
        case 0x43: { uint32_t u; memcpy(&u, pc, 4); pc += 4; PUSH(u); break; }
        case 0x44: { uint64_t u; memcpy(&u, pc, 8); pc += 8; PUSH(u); break; }
        /* i32 compare */
        case 0x45: TOP = VI32(U32(TOP) == 0); break;
        case 0x46: BIN32(a == b); break;
        case 0x47: BIN32(a != b); break;
        case 0x48: BIN32((int32_t)a < (int32_t)b); break;
        case 0x49: BIN32(a < b); break;
        case 0x4A: BIN32((int32_t)a > (int32_t)b); break;
        case 0x4B: BIN32(a > b); break;
        case 0x4C: BIN32((int32_t)a <= (int32_t)b); break;
        case 0x4D: BIN32(a <= b); break;
        case 0x4E: BIN32((int32_t)a >= (int32_t)b); break;
        case 0x4F: BIN32(a >= b); break;
        /* i64 compare */
        case 0x50: TOP = VI32(U64(TOP) == 0); break;
        case 0x51: CMP64(a == b); break;
        case 0x52: CMP64(a != b); break;
        case 0x53: CMP64((int64_t)a < (int64_t)b); break;
        case 0x54: CMP64(a < b); break;
        case 0x55: CMP64((int64_t)a > (int64_t)b); break;
        case 0x56: CMP64(a > b); break;
        case 0x57: CMP64((int64_t)a <= (int64_t)b); break;
        case 0x58: CMP64(a <= b); break;
        case 0x59: CMP64((int64_t)a >= (int64_t)b); break;
        case 0x5A: CMP64(a >= b); break;
        /* float compare */
        case 0x5B: F32CMP(a == b); break;
        case 0x5C: F32CMP(a != b); break;
        case 0x5D: F32CMP(a < b); break;
        case 0x5E: F32CMP(a > b); break;
        case 0x5F: F32CMP(a <= b); break;
        case 0x60: F32CMP(a >= b); break;
        case 0x61: F64CMP(a == b); break;
        case 0x62: F64CMP(a != b); break;
        case 0x63: F64CMP(a < b); break;
        case 0x64: F64CMP(a > b); break;
        case 0x65: F64CMP(a <= b); break;
        case 0x66: F64CMP(a >= b); break;
        /* i32 arithmetic */
        case 0x67: { uint32_t a = U32(TOP); TOP = VI32(a ? __builtin_clz(a) : 32); break; }
        case 0x68: { uint32_t a = U32(TOP); TOP = VI32(a ? __builtin_ctz(a) : 32); break; }
        case 0x69: TOP = VI32(__builtin_popcount(U32(TOP))); break;
        case 0x6A: BIN32(a + b); break;
        case 0x6B: BIN32(a - b); break;
        case 0x6C: BIN32(a * b); break;
        case 0x6D: {
            int32_t b = I32(POP()), a = I32(TOP);
            if (!b) trap(m, "integer divide by zero");
            if (a == INT32_MIN && b == -1) trap(m, "integer overflow");
            TOP = VI32(a / b);
            break;
        }
        case 0x6E: { uint32_t b = U32(POP()), a = U32(TOP); if (!b) trap(m, "integer divide by zero"); TOP = VI32(a / b); break; }
        case 0x6F: {
            int32_t b = I32(POP()), a = I32(TOP);
            if (!b) trap(m, "integer divide by zero");
            TOP = VI32(b == -1 ? 0 : a % b);
            break;
        }
        case 0x70: { uint32_t b = U32(POP()), a = U32(TOP); if (!b) trap(m, "integer divide by zero"); TOP = VI32(a % b); break; }
        case 0x71: BIN32(a & b); break;
        case 0x72: BIN32(a | b); break;
        case 0x73: BIN32(a ^ b); break;
        case 0x74: BIN32(a << (b & 31)); break;
        case 0x75: BIN32((uint32_t)((int32_t)a >> (b & 31))); break;
        case 0x76: BIN32(a >> (b & 31)); break;
        case 0x77: BIN32((a << (b & 31)) | (a >> ((32 - (b & 31)) & 31))); break;
        case 0x78: BIN32((a >> (b & 31)) | (a << ((32 - (b & 31)) & 31))); break;
        /* i64 arithmetic */
        case 0x79: { uint64_t a = U64(TOP); TOP = a ? (PwVal)__builtin_clzll(a) : 64; break; }
        case 0x7A: { uint64_t a = U64(TOP); TOP = a ? (PwVal)__builtin_ctzll(a) : 64; break; }
        case 0x7B: TOP = (PwVal)__builtin_popcountll(U64(TOP)); break;
        case 0x7C: BIN64(a + b); break;
        case 0x7D: BIN64(a - b); break;
        case 0x7E: BIN64(a * b); break;
        case 0x7F: {
            int64_t b = I64(POP()), a = I64(TOP);
            if (!b) trap(m, "integer divide by zero");
            if (a == INT64_MIN && b == -1) trap(m, "integer overflow");
            TOP = (PwVal)(a / b);
            break;
        }
        case 0x80: { uint64_t b = U64(POP()), a = U64(TOP); if (!b) trap(m, "integer divide by zero"); TOP = a / b; break; }
        case 0x81: {
            int64_t b = I64(POP()), a = I64(TOP);
            if (!b) trap(m, "integer divide by zero");
            TOP = (PwVal)(b == -1 ? 0 : a % b);
            break;
        }
        case 0x82: { uint64_t b = U64(POP()), a = U64(TOP); if (!b) trap(m, "integer divide by zero"); TOP = a % b; break; }
        case 0x83: BIN64(a & b); break;
        case 0x84: BIN64(a | b); break;
        case 0x85: BIN64(a ^ b); break;
        case 0x86: BIN64(a << (b & 63)); break;
        case 0x87: BIN64((uint64_t)((int64_t)a >> (b & 63))); break;
        case 0x88: BIN64(a >> (b & 63)); break;
        case 0x89: BIN64((a << (b & 63)) | (a >> ((64 - (b & 63)) & 63))); break;
        case 0x8A: BIN64((a >> (b & 63)) | (a << ((64 - (b & 63)) & 63))); break;
        /* f32 arithmetic */
        case 0x8B: TOP = VI32(U32(TOP) & 0x7FFFFFFFu); break;
        case 0x8C: TOP = VI32(U32(TOP) ^ 0x80000000u); break;
        case 0x8D: TOP = vf32(ceilf(f32of(TOP))); break;
        case 0x8E: TOP = vf32(floorf(f32of(TOP))); break;
        case 0x8F: TOP = vf32(truncf(f32of(TOP))); break;
        case 0x90: TOP = vf32(rintf(f32of(TOP))); break;
        case 0x91: TOP = vf32(sqrtf(f32of(TOP))); break;
        case 0x92: F32BIN(a + b); break;
        case 0x93: F32BIN(a - b); break;
        case 0x94: F32BIN(a * b); break;
        case 0x95: F32BIN(a / b); break;
        case 0x96: F32BIN(fmin32(a, b)); break;
        case 0x97: F32BIN(fmax32(a, b)); break;
        case 0x98: { uint32_t b = U32(POP()), a = U32(TOP); TOP = VI32((a & 0x7FFFFFFFu) | (b & 0x80000000u)); break; }
        /* f64 arithmetic */
        case 0x99: TOP = TOP & 0x7FFFFFFFFFFFFFFFull; break;
        case 0x9A: TOP = TOP ^ 0x8000000000000000ull; break;
        case 0x9B: TOP = vf64(ceil(f64of(TOP))); break;
        case 0x9C: TOP = vf64(floor(f64of(TOP))); break;
        case 0x9D: TOP = vf64(trunc(f64of(TOP))); break;
        case 0x9E: TOP = vf64(rint(f64of(TOP))); break;
        case 0x9F: TOP = vf64(sqrt(f64of(TOP))); break;
        case 0xA0: F64BIN(a + b); break;
        case 0xA1: F64BIN(a - b); break;
        case 0xA2: F64BIN(a * b); break;
        case 0xA3: F64BIN(a / b); break;
        case 0xA4: F64BIN(fmin64(a, b)); break;
        case 0xA5: F64BIN(fmax64(a, b)); break;
        case 0xA6: { uint64_t b = U64(POP()), a = U64(TOP); TOP = (a & 0x7FFFFFFFFFFFFFFFull) | (b & 0x8000000000000000ull); break; }
        /* conversions */
        case 0xA7: TOP = VI32((uint32_t)U64(TOP)); break;
        case 0xA8: { float x = f32of(TOP); if (x != x) trap(m, "invalid conversion to integer"); if (!(x >= -2147483648.0f && x < 2147483648.0f)) trap(m, "integer overflow"); TOP = VI32((int32_t)x); break; }
        case 0xA9: { float x = f32of(TOP); if (x != x) trap(m, "invalid conversion to integer"); if (!(x > -1.0f && x < 4294967296.0f)) trap(m, "integer overflow"); TOP = VI32((uint32_t)x); break; }
        case 0xAA: { double x = f64of(TOP); if (x != x) trap(m, "invalid conversion to integer"); if (!(x > -2147483649.0 && x < 2147483648.0)) trap(m, "integer overflow"); TOP = VI32((int32_t)x); break; }
        case 0xAB: { double x = f64of(TOP); if (x != x) trap(m, "invalid conversion to integer"); if (!(x > -1.0 && x < 4294967296.0)) trap(m, "integer overflow"); TOP = VI32((uint32_t)x); break; }
        case 0xAC: TOP = (PwVal)(int64_t)(int32_t)U32(TOP); break;
        case 0xAD: TOP = (PwVal)U32(TOP); break;
        case 0xAE: { float x = f32of(TOP); if (x != x) trap(m, "invalid conversion to integer"); if (!(x >= -9223372036854775808.0f && x < 9223372036854775808.0f)) trap(m, "integer overflow"); TOP = (PwVal)(int64_t)x; break; }
        case 0xAF: { float x = f32of(TOP); if (x != x) trap(m, "invalid conversion to integer"); if (!(x > -1.0f && x < 18446744073709551616.0f)) trap(m, "integer overflow"); TOP = (PwVal)(uint64_t)x; break; }
        case 0xB0: { double x = f64of(TOP); if (x != x) trap(m, "invalid conversion to integer"); if (!(x >= -9223372036854775808.0 && x < 9223372036854775808.0)) trap(m, "integer overflow"); TOP = (PwVal)(int64_t)x; break; }
        case 0xB1: { double x = f64of(TOP); if (x != x) trap(m, "invalid conversion to integer"); if (!(x > -1.0 && x < 18446744073709551616.0)) trap(m, "integer overflow"); TOP = (PwVal)(uint64_t)x; break; }
        case 0xB2: TOP = vf32((float)I32(TOP)); break;
        case 0xB3: TOP = vf32((float)U32(TOP)); break;
        case 0xB4: TOP = vf32((float)I64(TOP)); break;
        case 0xB5: TOP = vf32((float)U64(TOP)); break;
        case 0xB6: TOP = vf32((float)f64of(TOP)); break;
        case 0xB7: TOP = vf64((double)I32(TOP)); break;
        case 0xB8: TOP = vf64((double)U32(TOP)); break;
        case 0xB9: TOP = vf64((double)I64(TOP)); break;
        case 0xBA: TOP = vf64((double)U64(TOP)); break;
        case 0xBB: TOP = vf64((double)f32of(TOP)); break;
        case 0xBC: case 0xBE: TOP = VI32(U32(TOP)); break;   /* reinterpret f32 <-> i32: same bits */
        case 0xBD: case 0xBF: break;                         /* reinterpret f64 <-> i64 */
        /* sign extension */
        case 0xC0: TOP = VI32((int32_t)(int8_t)U32(TOP)); break;
        case 0xC1: TOP = VI32((int32_t)(int16_t)U32(TOP)); break;
        case 0xC2: TOP = (PwVal)(int64_t)(int8_t)TOP; break;
        case 0xC3: TOP = (PwVal)(int64_t)(int16_t)TOP; break;
        case 0xC4: TOP = (PwVal)(int64_t)(int32_t)TOP; break;
        case 0xD0: pc++; PUSH(VI32(0)); break;               /* ref.null (as a null table index) */
        case 0xD1: TOP = VI32(U32(TOP) == 0); break;         /* ref.is_null */
        case 0xFC: {
            uint32_t sub = leb_u(&pc);
            switch (sub) {
            case 0: { float x = f32of(TOP); TOP = VI32(x != x ? 0 : x <= -2147483648.0f ? INT32_MIN : x >= 2147483648.0f ? INT32_MAX : (int32_t)x); break; }
            case 1: { float x = f32of(TOP); TOP = VI32(x != x || x <= -1.0f ? 0 : x >= 4294967296.0f ? UINT32_MAX : (uint32_t)x); break; }
            case 2: { double x = f64of(TOP); TOP = VI32(x != x ? 0 : x <= -2147483649.0 ? INT32_MIN : x >= 2147483648.0 ? INT32_MAX : (int32_t)x); break; }
            case 3: { double x = f64of(TOP); TOP = VI32(x != x || x <= -1.0 ? 0 : x >= 4294967296.0 ? UINT32_MAX : (uint32_t)x); break; }
            case 4: { float x = f32of(TOP); TOP = (PwVal)(x != x ? 0 : x < -9223372036854775808.0f ? INT64_MIN : x >= 9223372036854775808.0f ? INT64_MAX : (int64_t)x); break; }
            case 5: { float x = f32of(TOP); TOP = (PwVal)(x != x || x <= -1.0f ? 0 : x >= 18446744073709551616.0f ? UINT64_MAX : (uint64_t)x); break; }
            case 6: { double x = f64of(TOP); TOP = (PwVal)(x != x ? 0 : x < -9223372036854775808.0 ? INT64_MIN : x >= 9223372036854775808.0 ? INT64_MAX : (int64_t)x); break; }
            case 7: { double x = f64of(TOP); TOP = (PwVal)(x != x || x <= -1.0 ? 0 : x >= 18446744073709551616.0 ? UINT64_MAX : (uint64_t)x); break; }
            case 8: {   /* memory.init */
                uint32_t seg = leb_u(&pc), n = U32(POP()), src = U32(POP()), dst;
                pc++;
                dst = U32(POP());
                if (seg >= m->ndata || m->data[seg].dropped || (uint64_t)src + n > m->data[seg].len) trap(m, "memory.init out of bounds");
                if (n) memcpy(ea(m, dst, 0, n), m->data[seg].bytes + src, n);
                break;
            }
            case 9: { uint32_t seg = leb_u(&pc); if (seg < m->ndata) m->data[seg].dropped = 1; break; }
            case 10: {   /* memory.copy */
                uint32_t n = U32(POP()), src = U32(POP()), dst = U32(POP());
                pc += 2;
                if (n) memmove(ea(m, dst, 0, n), ea(m, src, 0, n), n);
                else { ea(m, dst, 0, 0); ea(m, src, 0, 0); }
                break;
            }
            case 11: {   /* memory.fill */
                uint32_t n = U32(POP()), v = U32(POP()), dst = U32(POP());
                pc++;
                if (n) memset(ea(m, dst, 0, n), (int)(v & 255), n);
                else ea(m, dst, 0, 0);
                break;
            }
            default: trap(m, "unsupported 0xFC instruction");
            }
            break;
        }
        default:
            trap(m, "unsupported instruction");
        }
    }
}

/* ---------------- loading ---------------- */
static int name_eq(const uint8_t *s, uint32_t n, const char *z) { return strlen(z) == n && !memcmp(s, z, n); }

static char *dupn(const uint8_t *s, uint32_t n) {
    char *d = malloc(n + 1);
    if (d) { memcpy(d, s, n); d[n] = 0; }
    return d;
}

/* Constant expression: i32/i64/f32/f64.const, global.get, i32/i64 add/sub/mul (extended-const), ref.func,
 * ref.null; up to `end`. */
static int const_expr(PwModule *m, Rd *r, PwVal *out) {
    PwVal st[16];
    int n = 0;
    for (;;) {
        uint8_t op = rd_byte(r);
        if (r->err) return 0;
        switch (op) {
        case 0x0B: if (n != 1) return 0; *out = st[0]; return 1;
        case 0x41: if (n == 16) return 0; st[n++] = VI32(rd_s32(r)); break;
        case 0x42: if (n == 16) return 0; st[n++] = (PwVal)rd_s64(r); break;
        case 0x43: if (n == 16 || r->end - r->p < 4) return 0; { uint32_t u; memcpy(&u, r->p, 4); r->p += 4; st[n++] = u; } break;
        case 0x44: if (n == 16 || r->end - r->p < 8) return 0; { uint64_t u; memcpy(&u, r->p, 8); r->p += 8; st[n++] = u; } break;
        case 0x23: { uint32_t g = rd_u32(r); if (n == 16 || g >= m->nglobals) return 0; st[n++] = m->globals[g].v; break; }
        case 0x6A: if (n < 2) return 0; n--; st[n - 1] = VI32(U32(st[n - 1]) + U32(st[n])); break;
        case 0x6B: if (n < 2) return 0; n--; st[n - 1] = VI32(U32(st[n - 1]) - U32(st[n])); break;
        case 0x6C: if (n < 2) return 0; n--; st[n - 1] = VI32(U32(st[n - 1]) * U32(st[n])); break;
        case 0x7C: if (n < 2) return 0; n--; st[n - 1] += st[n]; break;
        case 0x7D: if (n < 2) return 0; n--; st[n - 1] -= st[n]; break;
        case 0x7E: if (n < 2) return 0; n--; st[n - 1] *= st[n]; break;
        case 0xD2: if (n == 16) return 0; st[n++] = rd_u32(r) + 1; break;   /* ref.func: function index + 1 */
        case 0xD0: if (n == 16) return 0; rd_byte(r); st[n++] = 0; break;
        default: return 0;
        }
    }
}

static const char *read_type(Rd *r, PwType *t) {
    uint32_t i, n;
    if (rd_byte(r) != 0x60) return "unsupported type form";
    n = rd_u32(r);
    if (n > PW_MAX_PARAMS) return "too many parameters";
    t->nparams = (uint8_t)n;
    for (i = 0; i < n; i++) {
        t->params[i] = rd_byte(r);
        if (t->params[i] < 0x7C || t->params[i] > 0x7F) return "unsupported value type";
    }
    n = rd_u32(r);
    if (n > 1) return "more than one result";
    t->nresults = (uint8_t)n;
    t->result = 0;
    if (n) {
        t->result = rd_byte(r);
        if (t->result < 0x7C || t->result > 0x7F) return "unsupported value type";
    }
    return r->err ? "truncated type" : 0;
}

static void limits(Rd *r, uint32_t *min) {
    uint8_t flags = rd_byte(r);
    *min = rd_u32(r);
    if (flags & 1) rd_u32(r);
}

void pw_free(PwModule *m) {
    uint32_t i;
    if (!m) return;
    for (i = 0; i < m->nfuncs; i++) { free(m->funcs[i].jump); free(m->funcs[i].elsep); }
    for (i = 0; i < m->nexports; i++) free(m->exports[i].name);
    free(m->types); free(m->funcs); free(m->globals); free(m->table); free(m->exports); free(m->data);
    free(m->vs); free(m->ls); free(m->bytes);
    free(m);
}

#define FAIL(msg) do { snprintf(err, errlen, "%s", msg); pw_free(m); return 0; } while (0)

PwModule *pw_load(const uint8_t *bytes, size_t len, const PwHost *host, uint32_t stack_size, char *err, size_t errlen) {
    PwModule *m = calloc(1, sizeof *m);
    Rd r;
    uint32_t mem_size = 0, mem_align = 0, table_size = 0, nfuncdecl = 0, i;
    const uint8_t *sec[13] = {0}, *secend[13] = {0};
    int dylink = 0;
    uint32_t stack_base = 0;

    if (!m) { snprintf(err, errlen, "out of memory"); return 0; }
    m->host = *host;
    if (len < 8 || memcmp(bytes, "\0asm\1\0\0\0", 8)) FAIL("not a wasm module (version 1)");
    if (!(m->bytes = malloc(len))) FAIL("out of memory");
    memcpy(m->bytes, bytes, len);
    r.p = m->bytes + 8; r.end = m->bytes + len; r.err = 0;
    while (r.p < r.end) {
        uint8_t id = rd_byte(&r);
        uint32_t n = rd_u32(&r);
        if (r.err || n > (uint32_t)(r.end - r.p)) FAIL("truncated section");
        if (id == 0) {
            Rd c = { r.p, r.p + n, 0 };
            uint32_t nl = rd_u32(&c);
            if (!c.err && nl <= (uint32_t)(c.end - c.p) && name_eq(c.p, nl, "dylink.0")) {
                c.p += nl;
                while (c.p < c.end && !c.err) {
                    uint8_t sub = rd_byte(&c);
                    uint32_t sl = rd_u32(&c);
                    const uint8_t *next = c.p + sl;
                    if (c.err || sl > (uint32_t)(c.end - c.p)) FAIL("bad dylink.0");
                    if (sub == 1) {
                        mem_size = rd_u32(&c); mem_align = rd_u32(&c);
                        table_size = rd_u32(&c); rd_u32(&c);
                        dylink = 1;
                    } else if (sub == 2) {
                        if (rd_u32(&c)) FAIL("the module needs other modules (dylink.0 needed)");
                    }
                    c.p = next;
                }
            }
        } else if (id <= 12) {
            if (sec[id]) FAIL("duplicate section");
            sec[id] = r.p; secend[id] = r.p + n;
        } else FAIL("unknown section");
        r.p += n;
    }
    if (!dylink) FAIL("not a side module (no dylink.0 section: link with -shared --experimental-pic)");
    if (mem_align > 16) FAIL("bad memory alignment");

    /* types */
    if (sec[1]) {
        Rd t = { sec[1], secend[1], 0 };
        m->ntypes = rd_u32(&t);
        if (m->ntypes > 100000 || !(m->types = calloc(m->ntypes + 1, sizeof *m->types))) FAIL("bad type section");
        for (i = 0; i < m->ntypes; i++) { const char *e = read_type(&t, &m->types[i]); if (e) FAIL(e); }
    }
    /* count functions */
    {
        uint32_t nimp = 0;
        if (sec[2]) {
            Rd t = { sec[2], secend[2], 0 };
            uint32_t n = rd_u32(&t);
            for (i = 0; i < n && !t.err; i++) {
                uint32_t a = rd_u32(&t); uint8_t kind;
                t.p += a; a = rd_u32(&t); t.p += a;
                kind = rd_byte(&t);
                if (kind == 0) { rd_u32(&t); nimp++; }
                else if (kind == 1) { uint32_t mn; rd_byte(&t); limits(&t, &mn); }
                else if (kind == 2) { uint32_t mn; limits(&t, &mn); }
                else if (kind == 3) { rd_byte(&t); rd_byte(&t); m->nglobals++; }
                else FAIL("unsupported import kind");
            }
            if (t.err) FAIL("truncated import section");
        }
        if (sec[3]) { Rd t = { sec[3], secend[3], 0 }; nfuncdecl = rd_u32(&t); }
        if (sec[6]) { Rd t = { sec[6], secend[6], 0 }; m->nglobals += rd_u32(&t); }
        m->nimports = nimp;
        m->nfuncs = nimp + nfuncdecl;
        if (m->nfuncs > 1000000 || m->nglobals > 100000) FAIL("too many functions or globals");
        if (!(m->funcs = calloc(m->nfuncs + 1, sizeof *m->funcs)) || !(m->globals = calloc(m->nglobals + 1, sizeof *m->globals)))
            FAIL("out of memory");
    }
    /* exports (names needed to resolve GOT entries the module satisfies itself) */
    if (sec[7]) {
        Rd t = { sec[7], secend[7], 0 };
        m->nexports = rd_u32(&t);
        if (m->nexports > 100000 || !(m->exports = calloc(m->nexports + 1, sizeof *m->exports))) FAIL("bad export section");
        for (i = 0; i < m->nexports; i++) {
            uint32_t n = rd_u32(&t);
            if (t.err || n > (uint32_t)(t.end - t.p)) FAIL("truncated export section");
            m->exports[i].name = dupn(t.p, n);
            t.p += n;
            m->exports[i].kind = rd_byte(&t);
            m->exports[i].index = rd_u32(&t);
        }
        if (t.err) FAIL("truncated export section");
    }
    /* memory and table for the module */
    if (!(m->memory_base = mem_size ? host->alloc(host->ud, mem_size, 1u << mem_align) : 0) && mem_size)
        FAIL("cannot allocate the module's data");
    if (!(stack_base = host->alloc(host->ud, stack_size, 16))) FAIL("cannot allocate the module's stack");
    m->mem_size_cache = host->mem_size(host->ud);
    m->tsize = table_size;
    /* imports */
    if (sec[2]) {
        Rd t = { sec[2], secend[2], 0 };
        uint32_t n = rd_u32(&t), fi = 0, gi = 0;
        for (i = 0; i < n; i++) {
            uint32_t ml = rd_u32(&t), nl;
            const uint8_t *mod = t.p, *nm;
            char *zmod, *zname;
            uint8_t kind;
            t.p += ml; nl = rd_u32(&t); nm = t.p; t.p += nl;
            kind = rd_byte(&t);
            zmod = dupn(mod, ml); zname = dupn(nm, nl);
            if (!zmod || !zname) { free(zmod); free(zname); FAIL("out of memory"); }
            if (kind == 0) {
                uint32_t ti = rd_u32(&t);
                if (ti >= m->ntypes) { free(zmod); free(zname); FAIL("bad import type"); }
                m->funcs[fi].type = ti;
                m->funcs[fi].import = host->func(host->ud, zmod, zname, &m->types[ti]);
                if (m->funcs[fi].import < 0) {
                    snprintf(err, errlen, "unknown import %s.%s", zmod, zname);
                    free(zmod); free(zname); pw_free(m); return 0;
                }
                fi++;
            } else if (kind == 1) {
                uint32_t mn; rd_byte(&t); limits(&t, &mn);
                if (mn > m->tsize) m->tsize = mn;
            } else if (kind == 2) {
                uint32_t mn; limits(&t, &mn);
            } else {
                PwGlobal *g = &m->globals[gi++];
                uint32_t v = 0, k;
                int ok = 0;
                g->type = rd_byte(&t); g->mut = rd_byte(&t);
                if (!strcmp(zmod, "env") && !strcmp(zname, "__memory_base")) { v = m->memory_base; ok = 1; }
                else if (!strcmp(zmod, "env") && !strcmp(zname, "__table_base")) { v = PW_TABLE_BASE; ok = 1; }
                else if (!strcmp(zmod, "env") && !strcmp(zname, "__stack_pointer")) { v = stack_base + stack_size; ok = 1; }
                else if (!strcmp(zmod, "GOT.mem") || !strcmp(zmod, "GOT.func")) {
                    for (k = 0; k < m->nexports; k++)   /* the module's own symbol: resolved below */
                        if (!strcmp(m->exports[k].name, zname) && m->exports[k].kind == (strcmp(zmod, "GOT.mem") ? 0 : 3)) break;
                    if (k < m->nexports) ok = 2;
                    else ok = host->global(host->ud, zmod, zname, &v);
                }
                if (!ok || g->type != PW_I32) {
                    snprintf(err, errlen, "unknown import %s.%s", zmod, zname);
                    free(zmod); free(zname); pw_free(m); return 0;
                }
                if (ok == 1) g->v = v;
                else { g->v = k; g->mut = 2; }   /* placeholder: export index k */
            }
            free(zmod); free(zname);
            if (t.err) FAIL("truncated import section");
        }
    }
    /* defined function types */
    if (sec[3]) {
        Rd t = { sec[3], secend[3], 0 };
        rd_u32(&t);
        for (i = 0; i < nfuncdecl; i++) {
            uint32_t ti = rd_u32(&t);
            if (ti >= m->ntypes) FAIL("bad function type");
            m->funcs[m->nimports + i].type = ti;
            m->funcs[m->nimports + i].import = -1;
        }
    }
    if (sec[4]) {
        Rd t = { sec[4], secend[4], 0 };
        uint32_t n = rd_u32(&t), mn;
        if (n > 1) FAIL("more than one table");
        if (n) { rd_byte(&t); limits(&t, &mn); if (mn > m->tsize) m->tsize = mn; }
    }
    if (sec[5]) FAIL("the module defines its own memory (link with --experimental-pic -shared)");
    /* globals */
    if (sec[6]) {
        Rd t = { sec[6], secend[6], 0 };
        uint32_t n = rd_u32(&t), gi = m->nglobals - n;
        for (i = 0; i < n; i++) {
            PwGlobal *g = &m->globals[gi + i];
            g->type = rd_byte(&t); g->mut = rd_byte(&t);
            if (!const_expr(m, &t, &g->v)) FAIL("bad global initialiser");
        }
    }
    /* GOT entries the module satisfies itself: data = __memory_base + the exported global; functions = a table slot */
    for (i = 0; i < m->nglobals; i++) {
        PwGlobal *g = &m->globals[i];
        if (g->mut == 2 && g->v < m->nexports) {
            const PwExport *e = &m->exports[g->v];
            if (e->kind == 3) {
                if (e->index >= m->nglobals) FAIL("bad export");
                g->v = VI32(m->memory_base + U32(m->globals[e->index].v));
            } else {
                uint32_t *nt = realloc(m->table, sizeof(uint32_t) * (m->tsize + 1));
                if (!nt) FAIL("out of memory");
                m->table = nt;
                m->table[m->tsize] = e->index + 1;
                g->v = VI32(PW_TABLE_BASE + m->tsize);
                m->tsize++;
                g->mut = 1;
                continue;
            }
            g->mut = 0;
        }
    }
    {
        uint32_t *nt = realloc(m->table, sizeof(uint32_t) * (m->tsize + 1));
        if (!nt) FAIL("out of memory");
        m->table = nt;
    }
    if (sec[9]) {
        Rd t = { sec[9], secend[9], 0 };
        uint32_t n = rd_u32(&t), s;
        for (s = 0; s < n; s++) {
            uint32_t flags = rd_u32(&t), count, k, off = 0;
            PwVal v = 0;
            int active = !(flags & 1), exprs = (flags & 4) != 0;
            if (flags > 7) FAIL("bad element segment");
            if (active) {
                if (flags & 2) rd_u32(&t);
                if (!const_expr(m, &t, &v)) FAIL("bad element offset");
                off = U32(v) - PW_TABLE_BASE;
            }
            if (flags & 3) rd_byte(&t);   /* elemkind or reftype */
            count = rd_u32(&t);
            for (k = 0; k < count; k++) {
                uint32_t fidx;
                if (exprs) { PwVal e; if (!const_expr(m, &t, &e)) FAIL("bad element"); fidx = U32(e) ? U32(e) - 1 : 0xFFFFFFFFu; }
                else fidx = rd_u32(&t);
                if (!active) continue;
                if ((uint64_t)off + k >= m->tsize) FAIL("element segment outside the table");
                if (fidx != 0xFFFFFFFFu && fidx >= m->nfuncs) FAIL("bad element function");
                m->table[off + k] = fidx == 0xFFFFFFFFu ? 0 : fidx + 1;
            }
            if (t.err) FAIL("truncated element section");
        }
    }
    /* code */
    if (nfuncdecl) {
        Rd t;
        if (!sec[10]) FAIL("missing code section");
        t.p = sec[10]; t.end = secend[10]; t.err = 0;
        if (rd_u32(&t) != nfuncdecl) FAIL("code and function sections differ");
        for (i = 0; i < nfuncdecl; i++) {
            PwFunc *f = &m->funcs[m->nimports + i];
            uint32_t size = rd_u32(&t), groups, g;
            Rd b;
            const char *e;
            if (t.err || size > (uint32_t)(t.end - t.p)) FAIL("truncated code section");
            b.p = t.p; b.end = t.p + size; b.err = 0;
            groups = rd_u32(&b);
            for (g = 0; g < groups; g++) {
                uint32_t k = rd_u32(&b);
                rd_byte(&b);
                f->nlocals += k;
                if (f->nlocals > 50000) FAIL("too many locals");
            }
            if (b.err) FAIL("truncated function");
            f->code = b.p; f->end = b.end;
            if ((e = scan_function(m, f)) != 0) {
                snprintf(err, errlen, "function %u: %s", (unsigned)(m->nimports + i), e);
                pw_free(m);
                return 0;
            }
            t.p += size;
        }
    }
    /* data */
    if (sec[11]) {
        Rd t = { sec[11], secend[11], 0 };
        m->ndata = rd_u32(&t);
        if (m->ndata > 100000 || !(m->data = calloc(m->ndata + 1, sizeof *m->data))) FAIL("bad data section");
        for (i = 0; i < m->ndata; i++) {
            uint32_t flags = rd_u32(&t), n;
            PwVal off = 0;
            if (flags == 2) rd_u32(&t);
            if (flags != 1 && !const_expr(m, &t, &off)) FAIL("bad data offset");
            n = rd_u32(&t);
            if (t.err || n > (uint32_t)(t.end - t.p)) FAIL("truncated data section");
            m->data[i].bytes = t.p; m->data[i].len = n;
            if (flags != 1) {
                if ((uint64_t)U32(off) + n > m->mem_size_cache) FAIL("data segment outside memory");
                if (n) memcpy((void *)(host->mem_base + U32(off)), t.p, n);
                m->data[i].dropped = 1;
            }
            t.p += n;
        }
    }
    if (!(m->vs = calloc(VSTACK, sizeof *m->vs)) || !(m->ls = calloc(LSTACK, sizeof *m->ls))) FAIL("out of memory");
    m->top = m->vs;
    /* start function, relocations, constructors */
    if (sec[8]) {
        Rd t = { sec[8], secend[8], 0 };
        uint32_t s = rd_u32(&t);
        if (s >= m->nfuncs) FAIL("bad start function");
        pw_call(m, (int)s, 0);
    }
    {
        static const char *const init[] = { "__wasm_apply_data_relocs", "__wasm_call_ctors" };
        int k;
        for (k = 0; k < 2; k++) {
            PwType ty;
            int f = pw_export(m, init[k], &ty);
            if (f >= 0 && !ty.nparams && !ty.nresults) pw_call(m, f, 0);
        }
    }
    err[0] = 0;
    return m;
}

int pw_export(const PwModule *m, const char *name, PwType *type) {
    uint32_t i;
    for (i = 0; i < m->nexports; i++)
        if (m->exports[i].kind == 0 && !strcmp(m->exports[i].name, name) && m->exports[i].index < m->nfuncs) {
            if (type) *type = m->types[m->funcs[m->exports[i].index].type];
            return (int)m->exports[i].index;
        }
    return -1;
}

const char *pw_export_name(const PwModule *m, int i, int *index) {
    int k = 0;
    uint32_t j;
    for (j = 0; j < m->nexports; j++)
        if (m->exports[j].kind == 0) {
            if (k++ == i) { if (index) *index = (int)m->exports[j].index; return m->exports[j].name; }
        }
    return 0;
}

PwVal pw_call(PwModule *m, int func, const PwVal *args) {
    const PwFunc *f = &m->funcs[func];
    const PwType *t = &m->types[f->type];
    PwVal *fp = m->top, *saved = m->top, r;
    if (fp + t->nparams + 1 > m->vs + VSTACK) trap(m, "call stack exhausted");
    if (t->nparams) memcpy(fp, args, sizeof(PwVal) * t->nparams);
    if (f->import >= 0) r = m->host.call(m->host.ud, f->import, t, fp);
    else { exec(m, (uint32_t)func, fp); r = t->nresults ? fp[0] : 0; }
    m->top = saved;
    return r;
}

uint32_t pw_memory_base(const PwModule *m) { return m->memory_base; }
