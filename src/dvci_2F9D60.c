#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", dvci_conv_fname);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", conv_cmp);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", dvci_charicmp);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", dvci_stricmp);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", analysis_flist);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", load_flist);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", search_fstate);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", get_fp_from_fname);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", dvci_init_flist);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", dvci_get_fstate);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", dvCiLoadFcache);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", dvCiLoadFpCache);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", dvCiIsExistFcache);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", dvCiSetRdMode);

INCLUDE_ASM("asm/nonmatchings/dvci_2F9D60", dvCiSetRootDir);

extern u8 dvg_ci_root_dir[];
u8 *dvCiGetRootDir(void);
u8 *dvCiGetRootDir(void)
{
    return dvg_ci_root_dir;
}
