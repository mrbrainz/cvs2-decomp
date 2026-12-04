#ifndef PORT_WASM_H
#define PORT_WASM_H
/* P188: a small WebAssembly interpreter for gameplay rule modules (docs/plugins.md "Rule modules").
 *
 * It runs the wasm side modules that clang/wasm-ld build with -fPIC --experimental-pic -shared (dylink.0): the
 * module's memory is the host's memory (`mem_base`, byte 0 = wasm address 0), its data goes where the host's
 * `alloc` puts it (__memory_base), its function table sits at PW_TABLE_BASE. Imports are resolved by the host:
 * functions by name (env.<name>), immutable i32 globals (GOT.mem.<name>, GOT.func.<name>); __stack_pointer,
 * __memory_base and __table_base are supplied here. An indirect call whose index is not in the module's table goes
 * to the host's `call_index` (in the port: a guest function pointer).
 *
 * Every load and store is bounds-checked against the host's memory size. A trap (unreachable, bounds, division by
 * zero, bad indirect call, stack overflow) calls the host's `trap` and does not return. Not supported: SIMD,
 * threads, exceptions, tail calls, memory.grow (returns -1), more than one result. Plain C99, any host. */
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define PW_TABLE_BASE 0x7F000000u   /* module function pointers: never a valid host table index */
#define PW_MAX_PARAMS 16

typedef uint64_t PwVal;   /* raw bits: i32 and f32 in the low 32 bits (high bits 0), i64 and f64 whole */

enum { PW_I32 = 0x7F, PW_I64 = 0x7E, PW_F32 = 0x7D, PW_F64 = 0x7C };

typedef struct PwType {
    uint8_t nparams, nresults;
    uint8_t params[PW_MAX_PARAMS];
    uint8_t result;          /* valid when nresults is 1 */
} PwType;

typedef struct PwHost {
    void *ud;
    uintptr_t mem_base;                     /* host address of wasm address 0 */
    uint32_t (*mem_size)(void *ud);         /* bytes addressable from mem_base */
    uint32_t (*alloc)(void *ud, uint32_t size, uint32_t align);   /* wasm address of new zeroed memory, 0 = none */
    /* An imported function: a handle >= 0, or -1 if unknown (the load fails). */
    int (*func)(void *ud, const char *module, const char *name, const PwType *t);
    PwVal (*call)(void *ud, int handle, const PwType *t, const PwVal *args);
    /* An imported immutable i32 global (GOT.mem.x, GOT.func.x): 1 and *out, or 0 if unknown. */
    int (*global)(void *ud, const char *module, const char *name, uint32_t *out);
    /* call_indirect to an index outside the module's table. */
    PwVal (*call_index)(void *ud, uint32_t index, const PwType *t, const PwVal *args);
    void (*trap)(void *ud, const char *why);   /* must not return */
} PwHost;

typedef struct PwModule PwModule;

/* Parses, links and initialises a module (data, relocations, constructors). Returns NULL and a reason in err. */
PwModule *pw_load(const uint8_t *bytes, size_t len, const PwHost *host, uint32_t stack_size, char *err, size_t errlen);
void pw_free(PwModule *m);
/* An exported function: its index (>= 0) and type, or -1. */
int pw_export(const PwModule *m, const char *name, PwType *type);
/* The name of export i (functions only) or NULL past the end; *index gets its function index. */
const char *pw_export_name(const PwModule *m, int i, int *index);
PwVal pw_call(PwModule *m, int func, const PwVal *args);
uint32_t pw_memory_base(const PwModule *m);

#ifdef __cplusplus
}
#endif
#endif
