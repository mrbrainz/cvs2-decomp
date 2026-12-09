/* dvci_2F9568/dvCiOpen ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    unsigned int lsn;
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} sceCdlFILE;
typedef struct {
    signed char used;
    signed char cached;
    signed char stat;
    signed char pad3;
    int fsize;
    int fsct;
    int unkC;
    int unk10;
    int unk14;
    sceCdlFILE fp;
    int unk3C;
} DVCI_OBJ;
typedef DVCI_OBJ *DVCI;
extern DVCI_OBJ dvg_ci_obj[40];

void dvci_call_errfn(void *, const char *);
DVCI dvci_alloc(void);
void dvci_free(DVCI);
void dvci_get_fstate(const char *, sceCdlFILE *);
void dvci_conv_fname(const char *, char *);
void SRD_WaitComplete(void);
int printf(const char *, ...);
int sceCdSearchFile(sceCdlFILE *, const char *);
extern char dvg_ci_fname[];
extern const char D_003D9590[], D_003D95B8[], D_003D95E0[], D_003D9610[], D_003D9638[];

DVCI dvCiOpen(const char *fname, void *dir, int rw)
{
    DVCI ci;

    if (fname == 0) {
        dvci_call_errfn(0, D_003D9590);
        return 0;
    }
    if (rw != 0) {
        dvci_call_errfn(0, D_003D95B8);
        return 0;
    }
    ci = dvci_alloc();
    if (ci == 0) {
        dvci_call_errfn(0, D_003D95E0);
        return 0;
    }
    dvci_get_fstate(fname, &ci->fp);
    if (ci->fp.size == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);
        SRD_WaitComplete();
        printf(D_003D9610, fname);
        if (sceCdSearchFile(&ci->fp, dvg_ci_fname) == 0) {
            dvci_call_errfn(0, D_003D9638);
            dvci_free(ci);
            return 0;
        }
        ci->cached = 0;
    } else {
        ci->cached = 1;
    }
    ci->fsize = ci->fp.size;
    ci->fsct = (ci->fp.size + 0x7FF) / 0x800;
    ci->unkC = 0;
    ci->unk14 = 0;
    ci->unk10 = 0;
    ci->stat = 0;
    ci->used = 1;
    return ci;
}
