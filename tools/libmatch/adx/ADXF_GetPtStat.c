/* adxf_2EE5E8/ADXF_GetPtStat ee-gcc2.9-991111 -O2 -G0 */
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
extern const char D_003D75D0[], D_003D7608[], D_003D7610[], D_003D7648[];

int ADXF_GetPtStat(int ptid)
{
    ADXF_PTINFO *pt;
    u16 *size;
    int stat;
    int i;

    if (ptid != adxf_ldptnw_ptid) {
        ADXERR_CallErrFunc1(D_003D75D0);
        return -3;
    }
    stat = ADXF_GetStat(adxf_ldptnw_hn);
    if (stat != 3) {
        return stat;
    }
    pt = adxf_ptinfo[ptid];
    size = pt->fnsct;
    if (pt->nfile == 0) {
        if (memcmp(D_0054FA8C, D_003D7608, 3) != 0) {
            ADXERR_CallErrFunc1(D_003D7610);
            adxf_CloseLdptnwHn();
            return 4;
        }
        if (LE32(&D_0054FA8C[1]) > 0x10000) {
            ADXERR_CallErrFunc1(D_003D7648);
            adxf_CloseLdptnwHn();
            return 4;
        }
        pt->nfile = pt->nentry = LE32(&D_0054FA8C[1]);
        pt->size = (pt->nfile + 0x118U / 2) / 2 * 4;
        pt->top = LE32(&D_0054FA8C[2]) / 2048;
        i = 3;
    } else {
        i = 1;
    }
    for (; i < 512; i += 2) {
        size[adxf_flno++] = (LE32(&D_0054FA8C[i]) + 2047) / 2048;
        if (adxf_flno >= pt->nfile) {
            adxf_CloseLdptnwHn();
            stat = 3;
            break;
        }
    }
    if (i >= 512) {
        if (ADXF_ReadNw32(adxf_ldptnw_hn, 1, D_0054FA8C) < 0) {
            adxf_CloseLdptnwHn();
            stat = 4;
        } else {
            stat = adxf_ldptnw_hn->stat;
        }
    }
    return stat;
}
