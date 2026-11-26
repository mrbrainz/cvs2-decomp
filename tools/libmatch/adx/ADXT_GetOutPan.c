typedef short s16;
typedef int s32;

typedef struct {
    char pad[0x42];
    s16 outpan[2];
} ADXT_OBJ;

s32 ADXT_GetOutPan(ADXT_OBJ *adxt, s32 ch) {
    return adxt->outpan[ch];
}
