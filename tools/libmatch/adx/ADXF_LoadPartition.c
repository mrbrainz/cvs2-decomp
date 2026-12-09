/* adxf_2EE5E8/ADXF_LoadPartition ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    u16 flid;
    u16 fnsct;
    int ofst;
} ADXF_ENTRY;
typedef struct _adxf_ptinfo {
    struct _adxf_ptinfo *next;
    int size;
    int nfile;
    u16 nentry;
    signed char type;
    signed char pad;
    char fname[256];
    void *curdir;
    u16 top;
    u16 fnsct[1];
} ADXF_PTINFO;
typedef struct { signed char used; signed char stat; } *ADXF;
#define LE32(p) ((((u8 *)(p))[0] | (((u8 *)(p))[2] << 16)) | ((((u8 *)(p))[3] << 24) | (((u8 *)(p))[1] << 8)))
extern ADXF_PTINFO *adxf_ptinfo[256];
extern char D_0054D9C8[];
extern int *D_0054FA88;
extern int *D_0054FA8C;
extern ADXF adxf_ldptnw_hn;
extern int adxf_ldptnw_ptid;
extern int adxf_flno;
void ADXERR_CallErrFunc1(const char *);
ADXF ADXF_Open(const char *, void *);
void ADXF_Close(ADXF);
int ADXF_GetStat(ADXF);
int ADXF_ReadNw32(ADXF, int, void *);
void adxf_CloseLdptnwHn(void);
int adxf_LoadData(ADXF, int, void *);
int adxf_ChkPrmPt(int, void *);
int adxf_ChkPrmGfr(int, int);
void *memset(void *, int, unsigned int);
int memcmp(const void *, const void *, unsigned int);
char *strncpy(char *, const char *, unsigned int);
extern const char D_003D74D0[], D_003D7500[], D_003D7530[];

int ADXF_LoadPartition(int ptid, const char *fname, ADXF_PTINFO *pt, int nfile)
{
    ADXF adxf;
    u16 *size;
    int ret;
    int retry;
    int flno;
    int i;
    int n;

    ret = adxf_ChkPrmPt(ptid, pt);
    if (ret < 0) {
        return ret;
    }
    adxf = ADXF_Open(fname, 0);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_003D74D0);
        return -1;
    }
    memset(pt, 0, 0x118);
    pt->next = 0;
    adxf_ptinfo[ptid] = pt;
    size = &pt->top;
    ret = -1;
    strncpy(pt->fname, fname, 256);
    flno = 0;
    retry = 0;
    pt->type = 0;
    D_0054FA88 = (int *)((unsigned int)D_0054D9C8 & 0xFFFFFFC0);
    D_0054FA8C = D_0054FA88;
    pt->nfile = 0;
    while (retry < 3) {
        if (adxf_LoadData(adxf, 1, D_0054FA8C) > 0) {
        if (pt->nfile == 0) {
            n = LE32(&D_0054FA8C[1]);
            if (n > 0x10000) {
                D_0054FA8C[1] = 0x10000;
                ret = -4;
                goto end;
            }
            pt->nfile = pt->nentry = (nfile < n) ? nfile : n;
            pt->size = (pt->nfile + 0x118U / 2) / 2 * 4;
            size[0] = LE32(&D_0054FA8C[2]) / 2048;
            i = 3;
        } else {
            i = 1;
        }
        for (; i < 512; i += 2) {
            flno++;
            size[flno] = (LE32(&D_0054FA8C[i]) + 2047) / 2048;
            if (flno >= pt->nfile) {
                ret = 0;
                goto end;
            }
        }
        retry = 0;
        } else {
            retry++;
        }
    }
    if (retry == 3) {
        ADXERR_CallErrFunc1(D_003D7500);
    }
end:
    if (ret == -4) {
        ADXERR_CallErrFunc1(D_003D7530);
    }
    ADXF_Close(adxf);
    return ret;
}
