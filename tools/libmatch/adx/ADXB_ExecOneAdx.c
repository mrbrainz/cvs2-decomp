/* adxb_2EBC28/ADXB_ExecOneAdx — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    s32 used;
    s32 stat;
    void *adxpd;
    char pad0C[0x70 - 0x0C];
    s32 wr70;
    s32 wr74;
    s32 wr78;
    char pad7C[0x88 - 0x7C];
    void (*getwr)(void *obj, s32 *a, s32 *b, s32 *c);
    void *getwr_obj;
    void (*addwr)(void *obj, s32 a, s32 b);
    void *addwr_obj;
    char pad98[0xA0 - 0x98];
    s32 xA0;
    s32 xA4;
} ADXB_OBJ;

s32 ADXPD_GetStat(void *adxpd);
void ADXPD_ExecHndl(void *adxpd);
void ADXPD_Reset(void *adxpd);
void ADXB_EvokeDecode(ADXB_OBJ *adxb);
void ADXB_EndDecode(ADXB_OBJ *adxb);

void ADXB_ExecOneAdx(ADXB_OBJ *adxb) {
    s32 st;

    if (adxb->stat == 1) {
        if (ADXPD_GetStat(adxb->adxpd) == 0) {
            adxb->getwr(adxb->getwr_obj, &adxb->wr70, &adxb->wr74, &adxb->wr78);
            ADXB_EvokeDecode(adxb);
            adxb->stat = 2;
        }
    }
    if (adxb->stat == 2) {
        ADXPD_ExecHndl(adxb->adxpd);
        st = ADXPD_GetStat(adxb->adxpd);
        if (st == 3) {
            ADXB_EndDecode(adxb);
            ADXPD_Reset(adxb->adxpd);
            adxb->addwr(adxb->addwr_obj, adxb->xA4, adxb->xA0);
            adxb->stat = st;
        }
    }
}
