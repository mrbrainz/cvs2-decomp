/* P188: gameplay rule modules in the native source port (docs/plugins.md "Rule modules").
 *
 * A gameplay plugin's "rules" names a wasm side module in its pack. It is run by the interpreter (host_wasm.c)
 * over the guest's own linear memory, so its pointers are guest pointers. Each function it exports under a rule
 * hook's name (tools/rule_hooks.txt) replaces that game function: the dispatcher tools/rule_hooks.py put under the
 * real name calls port_rules_call. Its imports are resolved by name in the build's symbol table (guest_symbols.c,
 * written by tools/wasm_link.py): game functions are called through the guest's function pointer emulation
 * (-sEMULATE_FUNCTION_POINTER_CASTS: every indirect call takes and returns raw 64-bit values, so one call form
 * carries any signature). wasm32 build only: elsewhere a rules module is refused. */

#include "port_rules.h"
#include "port_wasm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HOOKS 64

static struct {
    PwModule *mod;
    char id[64];
    int func[MAX_HOOKS];   /* module function per hook, -1 = vanilla */
    int nhooks;
} rl;

#if defined(__wasm__)

struct port_guest_symbol { const char *name; unsigned int addr; unsigned char func; };
extern const struct port_guest_symbol port_guest_symbols[];
extern const int port_guest_symbol_count;
extern int port_rule_hook_on[];
extern const int port_rule_hook_count;
extern const struct port_rule_hook_info { const char *name, *sig; } port_rule_hook_info[];

static uint32_t *handles;   /* imported function -> guest function pointer */
static int nhandles;

static const struct port_guest_symbol *find_symbol(const char *name) {
    int lo = 0, hi = port_guest_symbol_count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2, c = strcmp(port_guest_symbols[mid].name, name);
        if (!c) return &port_guest_symbols[mid];
        if (c < 0) lo = mid + 1; else hi = mid - 1;
    }
    return 0;
}

static uint32_t h_mem_size(void *ud) { (void)ud; return (uint32_t)(__builtin_wasm_memory_size(0) * 65536u); }

static uint32_t h_alloc(void *ud, uint32_t size, uint32_t align) {
    void *p = 0;
    (void)ud;
    if (align < sizeof(void *)) align = sizeof(void *);
    if (posix_memalign(&p, align, size ? size : 1)) return 0;
    memset(p, 0, size);
    return (uint32_t)(uintptr_t)p;
}

static int add_handle(uint32_t fn) {
    uint32_t *n = realloc(handles, sizeof *handles * (size_t)(nhandles + 1));
    if (!n) return -1;
    handles = n;
    handles[nhandles] = fn;
    return nhandles++;
}

static int h_func(void *ud, const char *module, const char *name, const PwType *t) {
    const struct port_guest_symbol *s;
    (void)ud; (void)t;
    if (strcmp(module, "env")) return -1;
    if (!strcmp(name, "memcpy")) return add_handle((uint32_t)(uintptr_t)memcpy);
    if (!strcmp(name, "memmove")) return add_handle((uint32_t)(uintptr_t)memmove);
    if (!strcmp(name, "memset")) return add_handle((uint32_t)(uintptr_t)memset);
    if (!strcmp(name, "abort")) return add_handle((uint32_t)(uintptr_t)abort);
    if (!(s = find_symbol(name)) || !s->func) return -1;
    return add_handle(s->addr);
}

typedef PwVal (*Uniform)(PwVal, PwVal, PwVal, PwVal, PwVal, PwVal, PwVal, PwVal,
                         PwVal, PwVal, PwVal, PwVal, PwVal, PwVal, PwVal, PwVal);

static void trap(const char *why) {
    fprintf(stderr, "[rules] %s: trap: %s\n", rl.id, why);
    abort();
}

static PwVal call_guest(uint32_t fn, const PwType *t, const PwVal *args) {
    PwVal a[16] = {0}, r;
    if (!fn) trap("call through a null function pointer");
    memcpy(a, args, sizeof(PwVal) * t->nparams);
    r = ((Uniform)(uintptr_t)fn)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7],
                                 a[8], a[9], a[10], a[11], a[12], a[13], a[14], a[15]);
    if (!t->nresults) return 0;
    return t->result == PW_I32 || t->result == PW_F32 ? (PwVal)(uint32_t)r : r;
}

static PwVal h_call(void *ud, int handle, const PwType *t, const PwVal *args) {
    (void)ud;
    return call_guest(handles[handle], t, args);
}

static PwVal h_call_index(void *ud, uint32_t index, const PwType *t, const PwVal *args) {
    (void)ud;
    return call_guest(index, t, args);
}

static int h_global(void *ud, const char *module, const char *name, uint32_t *out) {
    const struct port_guest_symbol *s = find_symbol(name);
    (void)ud;
    if (!s) return 0;
    if (!strcmp(module, "GOT.mem") && !s->func) { *out = s->addr; return 1; }
    if (!strcmp(module, "GOT.func") && s->func) { *out = s->addr; return 1; }
    return 0;
}

static void h_trap(void *ud, const char *why) { (void)ud; trap(why); }

static void sig_of(const PwType *t, char *out) {
    int i, n = 0;
    for (i = 0; i < t->nparams; i++) out[n++] = "FfIi"[t->params[i] - PW_F64];
    out[n++] = ':';
    out[n++] = t->nresults ? "FfIi"[t->result - PW_F64] : 'v';
    out[n] = 0;
}

static char errbuf[256];

const char *port_rules_load(const char *path, const char *id) {
    FILE *f;
    long len;
    uint8_t *bytes;
    PwHost host;
    int i, k, used = 0, idx;
    const char *name;

    port_rules_reset();
    snprintf(rl.id, sizeof rl.id, "%s", id);
    if (port_rule_hook_count > MAX_HOOKS) return "this build has more rule hooks than host_rules.c holds";
    if (!(f = fopen(path, "rb"))) return "rules module missing";
    fseek(f, 0, SEEK_END);
    len = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (len <= 0 || len > (16 << 20) || !(bytes = malloc((size_t)len))) { fclose(f); return "rules module unreadable"; }
    if (fread(bytes, 1, (size_t)len, f) != (size_t)len) { fclose(f); free(bytes); return "rules module unreadable"; }
    fclose(f);
    memset(&host, 0, sizeof host);
    host.mem_base = 0;
    host.mem_size = h_mem_size; host.alloc = h_alloc; host.func = h_func; host.call = h_call;
    host.global = h_global; host.call_index = h_call_index; host.trap = h_trap;
    rl.mod = pw_load(bytes, (size_t)len, &host, 256 * 1024, errbuf, sizeof errbuf);
    free(bytes);
    if (!rl.mod) return errbuf;
    rl.nhooks = port_rule_hook_count;
    for (k = 0; k < rl.nhooks; k++) rl.func[k] = -1;
    for (i = 0; (name = pw_export_name(rl.mod, i, &idx)) != 0; i++) {
        PwType t;
        char sig[PW_MAX_PARAMS + 4];
        if (!strncmp(name, "__", 2)) continue;   /* __wasm_apply_data_relocs, __wasm_call_ctors */
        for (k = 0; k < rl.nhooks; k++)
            if (!strcmp(port_rule_hook_info[k].name, name)) break;
        if (k == rl.nhooks) {
            snprintf(errbuf, sizeof errbuf, "rules module exports %s, which is not a rule hook of this game", name);
            port_rules_reset();
            return errbuf;
        }
        pw_export(rl.mod, name, &t);
        sig_of(&t, sig);
        if (strcmp(sig, port_rule_hook_info[k].sig)) {
            snprintf(errbuf, sizeof errbuf, "rules module %s has type %s, the hook wants %s", name, sig,
                     port_rule_hook_info[k].sig);
            port_rules_reset();
            return errbuf;
        }
        rl.func[k] = idx;
        used++;
    }
    if (!used) { port_rules_reset(); return "rules module overrides no rule hook"; }
    for (k = 0; k < rl.nhooks; k++) port_rule_hook_on[k] = rl.func[k] >= 0;
    return 0;
}

void port_rules_reset(void) {
    int k;
    for (k = 0; k < rl.nhooks; k++) port_rule_hook_on[k] = 0;
    pw_free(rl.mod);   /* its data and stack stay allocated: guest code may still hold pointers into them */
    rl.mod = 0;
    rl.nhooks = 0;
    free(handles);
    handles = 0;
    nhandles = 0;
}

unsigned long long port_rules_call(int hook, const unsigned long long *args) {
    if (!rl.mod || hook < 0 || hook >= rl.nhooks || rl.func[hook] < 0) trap("hook called with no rules module");
    return pw_call(rl.mod, rl.func[hook], args);
}

#else   /* the 64-bit builds have no guest symbol table: rule modules run only in the wasm32 port */

const char *port_rules_load(const char *path, const char *id) {
    (void)path; (void)id;
    return "rule modules need the wasm32 native port";
}
void port_rules_reset(void) { rl.mod = 0; }
unsigned long long port_rules_call(int hook, const unsigned long long *args) {
    (void)hook; (void)args;
    abort();
}

#endif

int port_rules_hooks(void) {
    int k, n = 0;
    for (k = 0; k < rl.nhooks; k++) n += rl.func[k] >= 0;
    return rl.mod ? n : 0;
}
