typedef struct {
    int f0;
    int f4;
    int f8;
    int stat;
    int f10;
    int nch;
    void *ibuf;
    int nblk;
    short *obuf_l;
    short *obuf_r;
} ADXPD_OBJ;

int ADXPD_EntrySte(ADXPD_OBJ *adxpd, void *ibuf, int nblk, short *obuf_l, short *obuf_r) {
    if (adxpd->stat == 0) {
        adxpd->nch = 2;
        adxpd->ibuf = ibuf;
        adxpd->nblk = nblk;
        adxpd->obuf_l = obuf_l;
        adxpd->obuf_r = obuf_r;
        return 1;
    }
    return 0;
}
