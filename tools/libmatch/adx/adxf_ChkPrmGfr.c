/* adxf_2EE5E8/adxf_ChkPrmGfr ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int unk0; int size; int nfile; } ADXF_PTINFO;
extern ADXF_PTINFO *adxf_ptinfo[256];
extern char D_003D7AA8[], D_003D7AD0[];
void ADXERR_CallErrFunc1(const char *);

int adxf_ChkPrmGfr(unsigned int ptid, int flid) {
    if (ptid >= 256) {
        ADXERR_CallErrFunc1(D_003D7AA8);
        return -3;
    }
    if (adxf_ptinfo[ptid] == 0) {
        ADXERR_CallErrFunc1(D_003D7AA8);
        return -3;
    }
    if (flid < 0 || flid >= adxf_ptinfo[ptid]->nfile) {
        ADXERR_CallErrFunc1(D_003D7AD0);
        return -3;
    }
    return 0;
}
