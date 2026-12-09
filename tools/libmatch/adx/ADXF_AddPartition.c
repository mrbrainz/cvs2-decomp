/* adxf_2EE5E8/ADXF_AddPartition ee-gcc2.9-991111 -O2 -G0 */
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
extern const char D_003D7680[], D_003D76A8[], D_003D76D8[];

int ADXF_AddPartition(int ptid, const char *fname, ADXF_PTINFO *pt, int nfile)
{
    ADXF adxf;
    ADXF_ENTRY *ent;
    int ret;
    int retry;
    int flno;
    int nentry;
    int i;
    int n;
    ADXF_ENTRY *e;

    ret = adxf_ChkPrmPt(ptid, pt);
    if (ret < 0) {
        return ret;
    }
    adxf = ADXF_Open(fname, 0);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_003D7680);
        return -1;
    }
    pt->next = adxf_ptinfo[ptid];
    adxf_ptinfo[ptid] = pt;
    ret = -1;
    strncpy(pt->fname, fname, 256);
    pt->type = 1;
    D_0054FA88 = (int *)((unsigned int)D_0054D9C8 & 0xFFFFFFC0);
    D_0054FA8C = D_0054FA88;
    pt->nfile = 0;
    ent = (ADXF_ENTRY *)&pt->top;
    flno = 0;
    nentry = 0;
    retry = 0;
    while (retry < 3) {
        if (adxf_LoadData(adxf, 1, D_0054FA8C) > 0) {
        i = 0;
        if (pt->nfile == 0) {
            n = LE32(&D_0054FA8C[1]);
            if (n > 0x10000) {
                D_0054FA8C[1] = 0x10000;
                ADXERR_CallErrFunc1(D_003D76A8);
                ret = -4;
                goto end;
            }
            pt->nfile = (nfile < n) ? nfile : n;
            i = 2;
        }
        while (i < 512) {
            if (LE32(&D_0054FA8C[i]) == 0) {
                i += 2;
            } else {
                e = &ent[nentry];
                nentry++;
                (*e).flid = flno;
                (*e).ofst = (LE32(&D_0054FA8C[i]) + 2047) / 2048;
                i += 4;
                (*e).fnsct = (LE32(&D_0054FA8C[i]) + 2047) / 2048;
                i += 4;
            }
            flno++;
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
        ADXERR_CallErrFunc1(D_003D76D8);
    }
end:
    pt->nentry = nentry;
    pt->size = pt->next->size + 0x114;
    pt->size += pt->nentry * 8;
    ADXF_Close(adxf);
    return ret;
}
