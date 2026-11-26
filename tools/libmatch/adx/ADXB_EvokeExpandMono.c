/* adxb_2EBC28/ADXB_EvokeExpandMono — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef short s16;

typedef struct {
    void *ibuf;
    s32 unk4[4];
    s16 *obuf;
    s32 unk18;
    s32 obufdist;
    s32 wpos;
} ADXB_SUB;

typedef struct {
    s32 unk0[2];
    void *adxpd;
    s32 unkC[17];
    ADXB_SUB sub;
} ADXB_OBJ;

void ADXPD_EntryMono(void *adxpd, void *ibuf, s32 nblk, s16 *obuf);
void ADXPD_Start(void *adxpd);

void ADXB_EvokeExpandMono(ADXB_OBJ *adxb, s32 nblk) {
    void *adxpd;
    s16 *obuf;
    ADXB_SUB *sub;

    adxpd = adxb->adxpd;
    sub = &adxb->sub;
    obuf = sub->obuf;
    ADXPD_EntryMono(adxpd, sub->ibuf, nblk, obuf + sub->wpos);
    ADXPD_Start(adxpd);
}
