#include "common.h"

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJRBF_CreateRmt);

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJMEM_CreateRmt);

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJUNI_CreateRmt);

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJRMT_Destroy);

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJRMT_GetUuid);

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJRMT_Reset);

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJRMT_GetChunk);

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJRMT_UngetChunk);

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJRMT_PutChunk);

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJRMT_GetNumData);

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJRMT_IsGetChunk);

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJRMT_Init);

INCLUDE_ASM("asm/nonmatchings/sjrmt", SJRMT_Finish);
