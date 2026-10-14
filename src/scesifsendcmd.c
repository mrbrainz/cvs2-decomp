#include "common.h"

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", _set_sreg);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", _change_addr);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", sceSifGetSreg);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", sceSifSetSreg);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", sceSifGetDataTable);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", sceSifInitCmd);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", sceSifExitCmd);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", sceSifSetCmdBuffer);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", sceSifSetSysCmdBuffer);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", sceSifAddCmdHandler);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", sceSifRemoveCmdHandler);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", _sceSifSendCmd);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", sceSifSendCmd);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", isceSifSendCmd);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", _sceSifCmdIntrHdlr);

INCLUDE_ASM("asm/nonmatchings/scesifsendcmd", sceSifWriteBackDCache);
