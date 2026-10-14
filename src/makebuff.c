#include "common.h"

INCLUDE_ASM("asm/nonmatchings/makebuff", wait_alarm);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrDelayThread);

INCLUDE_ASM("asm/nonmatchings/makebuff", sdr_initQue);

INCLUDE_ASM("asm/nonmatchings/makebuff", sdr_initDev);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrInit);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrSeReq);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrSeChg);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrPortMasterVol);

INCLUDE_ASM("asm/nonmatchings/makebuff", sdr_dmaadr_set);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrDmaLoadReq);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrPortClr);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrAllStop);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrPortStop);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrSetOutputMode);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrSendReq);

INCLUDE_ASM("asm/nonmatchings/makebuff", cb_sifRpc);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrGetStateSend);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrGetStateReceive);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrGetState);

INCLUDE_ASM("asm/nonmatchings/makebuff", makebuff_tq);

INCLUDE_ASM("asm/nonmatchings/makebuff", makebuff_vmix);

INCLUDE_ASM("asm/nonmatchings/makebuff", makebuff8);

INCLUDE_ASM("asm/nonmatchings/makebuff", makebuff);

INCLUDE_ASM("asm/nonmatchings/makebuff", makebuff_ext);

INCLUDE_ASM("asm/nonmatchings/makebuff", sending_req);
