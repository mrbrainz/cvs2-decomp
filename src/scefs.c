#include "common.h"

INCLUDE_ASM("asm/nonmatchings/scefs", _sceFsIobSemaMK);

INCLUDE_ASM("asm/nonmatchings/scefs", new_iob);

INCLUDE_ASM("asm/nonmatchings/scefs", get_iob);

INCLUDE_ASM("asm/nonmatchings/scefs", _sceFs_Rcv_Intr);

INCLUDE_ASM("asm/nonmatchings/scefs", _sceFsSemInit);

INCLUDE_ASM("asm/nonmatchings/scefs", _sceFsWaitS);

INCLUDE_ASM("asm/nonmatchings/scefs", _sceFsSigSema);

INCLUDE_ASM("asm/nonmatchings/scefs", scePowerOffHandler);

INCLUDE_ASM("asm/nonmatchings/scefs", _sceFs_Poff_Intr);

INCLUDE_ASM("asm/nonmatchings/scefs", sceFsInit);

INCLUDE_ASM("asm/nonmatchings/scefs", _fs_version);

INCLUDE_ASM("asm/nonmatchings/scefs", sceFsReset);

INCLUDE_ASM("asm/nonmatchings/scefs", sceOpen);

INCLUDE_ASM("asm/nonmatchings/scefs", sceClose);

INCLUDE_ASM("asm/nonmatchings/scefs", sceLseek);

INCLUDE_ASM("asm/nonmatchings/scefs", sceRead);

INCLUDE_ASM("asm/nonmatchings/scefs", sceWrite);

INCLUDE_ASM("asm/nonmatchings/scefs", sceIoctl);

INCLUDE_ASM("asm/nonmatchings/scefs", sceIoctl2);

INCLUDE_ASM("asm/nonmatchings/scefs", _sceCallCode);

INCLUDE_ASM("asm/nonmatchings/scefs", sceRemove);

INCLUDE_ASM("asm/nonmatchings/scefs", sceMkdir);

INCLUDE_ASM("asm/nonmatchings/scefs", sceRmdir);

INCLUDE_ASM("asm/nonmatchings/scefs", sceFormat);

INCLUDE_ASM("asm/nonmatchings/scefs", sceAddDrv);

INCLUDE_ASM("asm/nonmatchings/scefs", sceDelDrv);

INCLUDE_ASM("asm/nonmatchings/scefs", sceDopen);

INCLUDE_ASM("asm/nonmatchings/scefs", sceDclose);

INCLUDE_ASM("asm/nonmatchings/scefs", sceDread);

INCLUDE_ASM("asm/nonmatchings/scefs", sceGetstat);

INCLUDE_ASM("asm/nonmatchings/scefs", sceChstat);

INCLUDE_ASM("asm/nonmatchings/scefs", sceRename);

INCLUDE_ASM("asm/nonmatchings/scefs", sceChdir);

INCLUDE_ASM("asm/nonmatchings/scefs", sceSync);

INCLUDE_ASM("asm/nonmatchings/scefs", sceMount);

INCLUDE_ASM("asm/nonmatchings/scefs", sceUmount);

INCLUDE_ASM("asm/nonmatchings/scefs", sceLseek64);

INCLUDE_ASM("asm/nonmatchings/scefs", sceDevctl);

INCLUDE_ASM("asm/nonmatchings/scefs", sceSymlink);

INCLUDE_ASM("asm/nonmatchings/scefs", sceReadlink);
