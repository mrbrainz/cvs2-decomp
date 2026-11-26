typedef int s32;
typedef unsigned int u32;

typedef struct {
    s32 unk0[3];
    s32 stat;
    s32 unk10[6];
    s32 unk28[2];
} ADXPD_OBJ;

void *memset(void *s, s32 c, u32 n);

void ADXPD_Stop(ADXPD_OBJ *adxpd) {
    adxpd->stat = 0;
    memset(adxpd->unk28, 0, 8);
}
