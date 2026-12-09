/* adx_2ED4A0/ADX_DecodeInfoExLoop ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
#define SWAP16(x) ((s16)((((x) >> 8) & 0xFF) | (((x) << 8) & 0xFF00)))
#define SWAP32(x) (((((x) >> 24) & 0xFF) | (((x) << 24) & 0xFF000000)) | ((((x) << 8) & 0xFF0000) | (((x) >> 8) & 0xFF00)))
typedef struct {
    s16 id;
    s16 ofst;
    char pad4[0x10];
    s16 insNsmpl;
    s16 nloop;
    s16 unk18;
    s16 type;
    s32 startPos;
    s32 startOfst;
    s32 endPos;
    s32 endOfst;
} ADX_LOOPINFO;
s32 ADX_DecodeInfoExLoop(ADX_LOOPINFO *data, s32 len, s32 *insNsmpl, s16 *nloop, s16 *type, s32 *startPos, s32 *startOfst, s32 *endPos, s32 *endOfst) {
    *nloop = 0;
    if (len < 0x30) return -1;
    if ((u16)SWAP16(data->id) != 0x8000) return -2;
    if (SWAP16(data->ofst) < 0x2C) return -1;
    *insNsmpl = SWAP16(data->insNsmpl);
    *nloop = SWAP16(data->nloop);
    if (*nloop != 1) return -2;
    *type = SWAP16(data->type);
    *startPos = SWAP32(data->startPos);
    *startOfst = SWAP32(data->startOfst);
    *endPos = SWAP32(data->endPos);
    *endOfst = SWAP32(data->endOfst);
    return 0;
}
