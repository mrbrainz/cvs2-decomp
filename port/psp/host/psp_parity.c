/* PSP per-flip state-hash parity tracer (clang o32, P22).
 *
 * When PORT_BOOT_STATE_HASH=<path> is set in env.txt, writes trace.csv with the
 * exact columns expected by port/tools/parity.py trace:
 *   flip,sys_ptr,sys_mode,fight_nodes,sys_hash,plw0_hash,plw1_hash,frame_hash
 *
 * Host-defined symbol pointers (SystemWork, Psw, player_work, port_guest_image)
 * and frame-heap pointers (port_mem_guest_addr) are mapped back to their PS2
 * addresses in guest_fnv() so hashes match try/parity_baseline/.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_parity.h"

#define GUEST_BLOCK_LO   0x37C780u
#define GUEST_BLOCK_HI   0x56B300u
#define GUEST_BLOCK_SIZE (GUEST_BLOCK_HI - GUEST_BLOCK_LO)

#define PS2_SYSTEMWORK_AT 0x0049D370u
#define PS2_PSW_AT        0x0049D5D0u
#define PS2_PLAYERWORK_AT 0x00481780u

extern unsigned char SystemWork[0x204];
extern uint16_t Psw[0x50 / 2];
extern unsigned char player_work[0xBA0];
extern unsigned char Work_chain_top[];
extern unsigned char port_guest_image[];
extern void stage_wk_move(void);
uintptr_t port_mem_guest_addr(uintptr_t p);

static FILE *state_trace;

static uint64_t fnv1a_64(const void *p, size_t n) {
    const unsigned char *b = (const unsigned char *)p;
    uint64_t h = 14695981039346656037ull;
    size_t i;
    for (i = 0; i < n; i++) {
        h ^= b[i];
        h *= 1099511628211ull;
    }
    return h;
}

/* Pointer fields of PLW (include/fields/PLW.txt) + em_read script pointers +0x4B4..0x4C8. */
static const uint16_t plw_ptrs[] = {
    0x014, 0x018, 0x02C, 0x0A0, 0x0B8, 0x160, 0x164, 0x168, 0x16C, 0x170, 0x174, 0x178,
    0x384, 0x388, 0x38C, 0x390, 0x394, 0x398, 0x39C, 0x3A0, 0x3A4, 0x3A8, 0x3AC, 0x3B0,
    0x4B4, 0x4B8, 0x4BC, 0x4C0, 0x4C4, 0x4C8, 0x4EC, 0x4F0, 0x54C, 0
};

/* Sys words holding plain numbers that can fall inside a host copy (P200). */
static const uint16_t sys_numbers[] = { 0x00C, 0x010, 0 };

static int offset_in_list(const uint16_t *list, size_t off) {
    for (; *list; list++) {
        if (*list == off) return 1;
    }
    return 0;
}

typedef struct {
    uint32_t ps2_at;
    uint32_t size;
    const void *live;
} GuestShadow;

static int map_guest_ptr(uint32_t w, uint32_t *out) {
    const GuestShadow shadows[] = {
        { PS2_SYSTEMWORK_AT, 0x204u, SystemWork },
        { PS2_PSW_AT,        0x050u, Psw },
        { PS2_PLAYERWORK_AT, 0xBA0u, player_work },
        { GUEST_BLOCK_LO,    GUEST_BLOCK_SIZE, port_guest_image },
    };
    size_t k;
    for (k = 0; k < sizeof(shadows) / sizeof(shadows[0]); k++) {
        uint32_t base = (uint32_t)(uintptr_t)shadows[k].live;
        if (w >= base && w - base < shadows[k].size) {
            *out = shadows[k].ps2_at + (w - base);
            return 1;
        }
    }
    return 0;
}

static uint64_t guest_fnv(const void *p, size_t n, const uint16_t *heap_ptrs) {
    static unsigned char copy[0x5D0];
    size_t i;
    if (n > sizeof(copy)) n = sizeof(copy);
    memcpy(copy, p, n);
    for (i = 0; i + 4 <= n; i += 4) {
        uint32_t w, mapped;
        memcpy(&w, copy + i, 4);
        if (heap_ptrs && !offset_in_list(heap_ptrs, i)) continue;
        if (!heap_ptrs && offset_in_list(sys_numbers, i)) continue;
        if (map_guest_ptr(w, &mapped)) {
            memcpy(copy + i, &mapped, 4);
        } else if (heap_ptrs && offset_in_list(heap_ptrs, i)) {
            uint32_t gw = (uint32_t)port_mem_guest_addr((uintptr_t)w);
            if (gw != 0) memcpy(copy + i, &gw, 4);
        }
    }
    return fnv1a_64(copy, n);
}

void psp_parity_init(void) {
    const char *p = getenv("PORT_BOOT_STATE_HASH");
    if (!p || !*p) return;
    state_trace = fopen(p, "w");
    if (!state_trace) {
        printf("[parity] failed to open %s\n", p);
        return;
    }
    fputs("flip,sys_ptr,sys_mode,fight_nodes,sys_hash,plw0_hash,plw1_hash,frame_hash\n", state_trace);
}

void psp_parity_on_flip(unsigned frame) {
    const unsigned char *s = SystemWork;
    unsigned n = frame + 1u;
    unsigned mode, nodes = 0;
    int handlers = 1;
    uint32_t node = 0;

    if (!state_trace) return;

    mode = (unsigned)s[0] | ((unsigned)s[1] << 8) | ((unsigned)s[2] << 16) | ((unsigned)s[3] << 24);
    memcpy(&node, Work_chain_top + 4 * 7, 4);
    while (node && nodes < 300u) {
        uint32_t next, fn;
        memcpy(&fn, (const void *)(uintptr_t)(node + 0x10u), 4);
        memcpy(&next, (const void *)(uintptr_t)(node + 0x0Cu), 4);
        if (fn != (uint32_t)(uintptr_t)stage_wk_move) handlers = 0;
        nodes++;
        node = next;
    }
    if (!handlers) nodes = 0;

    fprintf(state_trace, "%u,%08x,%08x,%u,%016llx,%016llx,%016llx,-\n",
            n, PS2_SYSTEMWORK_AT, mode, nodes,
            (unsigned long long)guest_fnv(SystemWork, 0x15A, NULL),
            (unsigned long long)guest_fnv(player_work, 0x5D0, plw_ptrs),
            (unsigned long long)guest_fnv(player_work + 0x5D0, 0x5D0, plw_ptrs));
}

void psp_parity_finish(void) {
    if (state_trace) {
        fflush(state_trace);
        fclose(state_trace);
        state_trace = NULL;
    }
}
