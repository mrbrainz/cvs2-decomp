/* adxb_2EBC28/ADXB_Create ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef short s16;
typedef struct {
    s16 used;
    s16 x02;
    s32 stat;
    void *adxpd;
    char pad0C[0x38 - 0xC];
    void *x38;
    s16 *pcmbuf;
    s32 bufsize;
    s32 bufdist;
    char pad48[0x88 - 0x48];
    void *getwr;
    void *getwr_obj;
    void *addwr;
    void *addwr_obj;
    char pad98[0xB8 - 0x98];
} ADXB_OBJ;
extern ADXB_OBJ adxb_obj[8];
void ADXB_Destroy(ADXB_OBJ *adxb);
void *ADXPD_Create(void);
void *memset(void *dst, int c, unsigned int n);
void adxb_DefGetWr();
void adxb_DefAddWr();

ADXB_OBJ *ADXB_Create(void *arg0, s16 *pcmbuf, s32 bufsize, s32 bufdist) {
    ADXB_OBJ *adxb;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (adxb_obj[i].used == 0) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    adxb = &adxb_obj[i];
    memset(adxb, 0, sizeof(*adxb));
    adxb->used = 1;
    adxb->adxpd = ADXPD_Create();
    if (adxb->adxpd == 0) {
        ADXB_Destroy(adxb);
        return 0;
    }
    adxb->x38 = arg0;
    adxb->pcmbuf = pcmbuf;
    adxb->bufsize = bufsize;
    adxb->bufdist = bufdist;
    adxb->getwr = adxb_DefGetWr;
    adxb->getwr_obj = adxb;
    adxb->addwr = adxb_DefAddWr;
    adxb->addwr_obj = adxb;
    return adxb;
}
