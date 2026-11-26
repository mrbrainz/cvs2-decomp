typedef short s16;
typedef int s32;

typedef struct {
    char pad[0x60];
    s16 ercode;
    s16 pad62;
    s32 edecpos;
    s16 edeccnt;
    s16 eshrtcnt;
} ADXT_OBJ;

void ADXT_ClearErrCode(ADXT_OBJ *adxt) {
    adxt->ercode = 0;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
}
