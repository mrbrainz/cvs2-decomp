/* adxf_2EE5E8/ADXF_GetFnameRangeEx ee-gcc2.9-991111 -O2 -G0 */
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
int ADXF_GetFnameRangeEx(int ptid, int flid, char *fname, void **dir, int *ofst, int *fnsct)
{
    ADXF_PTINFO *pt;
    ADXF_ENTRY *ent;
    ADXF_ENTRY *e;
    u16 *size;
    int i;
    int ret;
    int top;

    ret = adxf_ChkPrmGfr(ptid, flid);
    if (ret < 0) {
        *dir = 0;
        *ofst = -1;
        *fnsct = -1;
        return ret;
    }
    for (pt = adxf_ptinfo[ptid]; pt->next != 0; pt = pt->next) {
        ent = (ADXF_ENTRY *)&pt->top;
        for (i = 0; i < pt->nentry; i++) {
            e = &ent[i];
            if (e->flid == flid) {
                strncpy(fname, pt->fname, 256);
                *dir = pt->curdir;
                *ofst = e->ofst;
                *fnsct = e->fnsct;
                return ret;
            }
        }
    }
    top = pt->top;
    size = pt->fnsct;
    for (i = 0; i < flid; i++) {
        top += size[i];
    }
    strncpy(fname, pt->fname, 256);
    *dir = pt->curdir;
    *ofst = top;
    *fnsct = size[flid];
    return ret;
}
