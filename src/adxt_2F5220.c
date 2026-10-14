#include "common.h"

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", adxt_trap_entry);

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", adxt_eos_entry);

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", adxt_set_outpan);

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", adxt_nlp_trap_entry);

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", adxt_stat_decinfo);

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", adxt_stat_prep);

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", adxt_stat_playing);

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", adxt_stat_decend);

void adxt_stat_playend(void) {
}

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", adxt_RcvrReplay);

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", ADXT_ExecErrChk);

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", ADXT_ExecErrChkPS2);

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", ADXT_ExecErrChkGc);

INCLUDE_ASM("asm/nonmatchings/adxt_2F5220", ADXT_ExecHndl);
