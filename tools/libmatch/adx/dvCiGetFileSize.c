/* dvci_2F9568/dvCiGetFileSize ee-gcc2.9-991111 -O2 -G0 */
typedef struct { unsigned int lsn; unsigned int size; char name[16]; unsigned char date[8]; unsigned int flag; } sceCdlFILE;
typedef struct { unsigned char trycount, spindlctrl, datapattern, pad; } sceCdRMode;
typedef struct {
    signed char used;
    signed char cached;
    signed char stat;
    signed char pad3;
    int fsize;
    int fsct;
    int ofst;
    int rdsct;
    void *buf;
    sceCdlFILE fp;
    sceCdRMode rmode;
} DVCI_OBJ;
typedef DVCI_OBJ *DVCI;
void dvci_call_errfn(void *, const char *);
void dvci_get_fstate(const char *, sceCdlFILE *);
void dvci_conv_fname(const char *, char *);
void SRD_WaitComplete(void);
int printf(const char *, ...);
int sceCdSearchFile(sceCdlFILE *, const char *);
extern char dvg_ci_fname[];
extern const char D_003D9508[], D_003D9538[], D_003D9560[];

int dvCiGetFileSize(const char *fname)
{
    sceCdlFILE fp;

    if (fname == 0) {
        dvci_call_errfn(0, D_003D9508);
        return 0;
    }
    dvci_get_fstate(fname, &fp);
    if (fp.size == 0) {
        SRD_WaitComplete();
        dvci_conv_fname(fname, dvg_ci_fname);
        if (sceCdSearchFile(&fp, dvg_ci_fname) == 0) {
            printf(D_003D9538, dvg_ci_fname);
            dvci_call_errfn(0, D_003D9560);
            return 0;
        }
    }
    return fp.size;
}
