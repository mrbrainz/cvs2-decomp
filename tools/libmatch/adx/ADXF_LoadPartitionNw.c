/* adxf_2EE5E8/ADXF_LoadPartitionNw ee-gcc2.9-991111 -O2 -G0 */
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
extern const char D_003D7560[], D_003D7598[];

int ADXF_LoadPartitionNw(int ptid, const char *fname, void *dir, ADXF_PTINFO *pt)
{
    int err;
    int ret;

    err = adxf_ChkPrmPt(ptid, pt);
    if (err < 0) {
        return err;
    }
    if (adxf_ldptnw_ptid >= 0) {
        ADXERR_CallErrFunc1(D_003D7560);
        return -1;
    }
    adxf_ldptnw_hn = ADXF_Open(fname, dir);
    if (adxf_ldptnw_hn == 0) {
        ADXERR_CallErrFunc1(D_003D7598);
        return -1;
    }
    adxf_ldptnw_ptid = ptid;
    adxf_flno = 0;
    memset(pt, 0, 0x118);
    pt->next = 0;
    adxf_ptinfo[ptid] = pt;
    strncpy(pt->fname, fname, 256);
    pt->curdir = dir;
    pt->type = 0;
    D_0054FA88 = (int *)((unsigned int)D_0054D9C8 & 0xFFFFFFC0);
    D_0054FA8C = D_0054FA88;
    ret = ADXF_ReadNw32(adxf_ldptnw_hn, 1, D_0054FA8C);
    if (ret < 0) {
        ADXF_Close(adxf_ldptnw_hn);
        return ret;
    }
    pt->nfile = 0;
    return 0;
}
