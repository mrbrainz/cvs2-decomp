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

void ADXPD_EntrySte(void *adxpd, void *ibuf, s32 nibuf, s16 *obuf_l, s16 *obuf_r);
void ADXPD_Start(void *adxpd);

void ADXB_EvokeExpandSte(ADXB_OBJ *adxb, s32 nblk) {
    void *adxpd = adxb->adxpd;
    ADXB_SUB *sub = &adxb->sub;
    s16 *obuf_l = sub->obuf + sub->wpos;

    ADXPD_EntrySte(adxpd, sub->ibuf, nblk * 2, obuf_l, obuf_l + sub->obufdist);
    ADXPD_Start(adxpd);
}
