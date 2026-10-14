#include "common.h"

INCLUDE_ASM("asm/nonmatchings/request", sceSifInitRpc);

INCLUDE_ASM("asm/nonmatchings/request", sceSifExitRpc);

INCLUDE_ASM("asm/nonmatchings/request", _sceRpcGetPacket);

INCLUDE_ASM("asm/nonmatchings/request", _sceRpcFreePacket);

INCLUDE_ASM("asm/nonmatchings/request", _sceRpcGetFPacket);

INCLUDE_ASM("asm/nonmatchings/request", _sceRpcGetFPacket2);

INCLUDE_ASM("asm/nonmatchings/request", _request_end);

INCLUDE_ASM("asm/nonmatchings/request", _request_rdata);

INCLUDE_ASM("asm/nonmatchings/request", sceSifGetOtherData);

INCLUDE_ASM("asm/nonmatchings/request", _search_svdata);

INCLUDE_ASM("asm/nonmatchings/request", _request_bind);

INCLUDE_ASM("asm/nonmatchings/request", sceSifBindRpc);

INCLUDE_ASM("asm/nonmatchings/request", _request_call);

INCLUDE_ASM("asm/nonmatchings/request", sceSifCallRpc);

INCLUDE_ASM("asm/nonmatchings/request", sceSifCheckStatRpc);

INCLUDE_ASM("asm/nonmatchings/request", sceSifSetRpcQueue);

INCLUDE_ASM("asm/nonmatchings/request", sceSifRegisterRpc);

INCLUDE_ASM("asm/nonmatchings/request", sceSifRemoveRpc);

INCLUDE_ASM("asm/nonmatchings/request", sceSifRemoveRpcQueue);

INCLUDE_ASM("asm/nonmatchings/request", sceSifGetNextRequest);

INCLUDE_ASM("asm/nonmatchings/request", sceSifExecRequest);

INCLUDE_ASM("asm/nonmatchings/request", sceSifRpcLoop);
