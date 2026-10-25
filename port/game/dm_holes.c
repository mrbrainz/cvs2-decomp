/* Host bodies for small src/dm.c functions that are still INCLUDE_ASM, transcribed from the asm
   (asm/nonmatchings/dm/<name>.s) so the native slice can run dm_data_set end to end.
   Weak: once the matching session matches a function in src/dm.c, the game C definition wins.
   Not matched C: offsets/branches follow the asm; names are the PLW.txt / ATKBOX field names. */
#include "common.h"
#include "plw.h"

s32 at_shl_ck(PLW *wk);

/* 0x147620: on guard (def +0x187 == -1) the attacker's +0x153 = -1; for a shell the owner's
   +0x194 = -2 (ATKBOX kind 2) or -1. */
__attribute__((weak)) void hit_flag_set(PLW *atk, PLW *def) {
    ATKBOX *ab = def->hit_atk;
    PLW *own = atk->owner;

    if (def->unk_187 != -1) return;
    atk->unk_153 = -1;
    if (at_shl_ck(atk) != 1) return;
    own->unk_194 = ab->kind == 2 ? -2 : -1;
}

/* 0x14AD20: defender side flag +0x185 (0 => pushback/launch x negated) from the attacker's dir and
   ATKBOX+0x0B: 4 = by position (and +0x18B = 5 when attacker +0x202 >= 25), 3 = by position inverted,
   >= 0 = xor with the value, < 0 = by position. */
__attribute__((weak)) void shock_set(PLW *atk, PLW *def) {
    s8 k;

    def->unk_185 = atk->dir;
    k = (s8)def->hit_atk->unk_0B[0];
    if (k == 4) {
        if (atk->unk_202 >= 25) def->unk_18B = 5;
        def->unk_185 = def->pos_x < atk->pos_x ? 0 : 1;
    } else if (k == 3) {
        def->unk_185 = atk->pos_x < def->pos_x ? 0 : 1;
    } else if (k >= 0) {
        def->unk_185 ^= (u8)k;
    } else {
        def->unk_185 = def->pos_x < atk->pos_x ? 0 : 1;
    }
}
