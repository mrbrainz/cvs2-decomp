/* Native counterparts of asm/nonmatchings/nando, weak so matched C wins. */
#include "common.h"
#include "plw.h"
#include "m2c.h"
extern SYS *Sys;
extern PLW player_work[2];

/* 0x199890..0x199964. The training/versus mode checks also reset both
   players' difficulty multipliers; they are not pure predicates. */
__attribute__((weak)) s32 training_nando_check(void) {
    s8 mode = M2C_FIELD(Sys, s8 *, 0x46);
    s8 state = M2C_FIELD(Sys, s8 *, 0x110);
    if (mode == 3) {
        if (!state) return 0;
        player_work[0].em_level = player_work[1].em_level = 16;
        return player_work[M2C_FIELD(Sys, s8 *, 0x2D) == 1].is_cpu;
    }
    if (mode == 2 || mode == 7) {
        player_work[0].em_level = player_work[1].em_level = 16;
        return player_work[0].is_cpu || player_work[1].is_cpu ? 1 : 0;
    }
    return state ? 0 : 1;
}

/* 0x199F60..0x199FA8: original keeps wk in live $a1 across the helper. */
__attribute__((weak)) s32 nando_check_ck(PLW *wk) {
    if (!training_nando_check()) return 1;
    if (M2C_FIELD(Sys, s8 *, 0x110)) return 1;
    return wk->is_cpu != 0;
}

void nando_calc(s32);
/* 0x19A080..0x19A0F8. The consecutive bne at 0x19A0D8 and 0x19A0E0
   compare the SAME loaded byte against 7 then 5. Preserve this unreachable
   award path rather than guessing an intended OR condition. */
__attribute__((weak)) void combo_nando(PLW *wk) {
    PLW *opp = wk->opp;
    s8 state;
    if (nando_check_ck(wk) || wk->combo_cnt < 2 || opp->routine_0 != 1 ||
        opp->routine_1) return;
    state = opp->routine_2;
    if (state != 7) return;
    if (state != 5) return;
    nando_calc(2);
}
