/* htci_2FA770/htCiOpen ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    signed char used;
    signed char cached;
    signed char stat;
    signed char phase;
    int unk4;
    int unk8;
    int fd;
    int fsize;
    int fsct;
    int pos;
    void *buf;
    int nsct;
} HTCI_OBJ;
typedef HTCI_OBJ *HTCI;
typedef struct {
    int fd;
    int size;
} __attribute__((aligned(8))) FSTATE;
extern HTCI_OBJ htg_ci_obj[13];
void htci_call_errfn(void *, const char *);
HTCI htci_alloc(void);
void htci_free(HTCI);
void htci_get_finf(const char *, FSTATE *);
void htci_conv_fname(const char *, char *);
int htCiGetFileSize(const char *);
void htci_wait_io(void);
void htci_wait_by_fd(int);
int sceOpen(const char *, int);
extern char htg_ci_fname[];
extern int htg_ci_open_mode;
extern const char D_003D9940[], D_003D9968[], D_003D9990[], D_003D99C0[], D_003D99E8[];

HTCI htCiOpen(const char *fname, void *dir, int rw)
{
    FSTATE st = {0, 0};
    HTCI ci;

    if (fname == 0) {
        htci_call_errfn(0, D_003D9940);
        return 0;
    }
    if (rw != 0) {
        htci_call_errfn(0, D_003D9968);
        return 0;
    }
    ci = htci_alloc();
    if (ci == 0) {
        htci_call_errfn(0, D_003D9990);
        return 0;
    }
    htci_get_finf(fname, &st);
    htci_conv_fname(fname, htg_ci_fname);
    if (st.size == 0) {
        ci->fsize = htCiGetFileSize(fname);
        if (ci->fsize == 0)
            htci_call_errfn(0, D_003D99C0);
        htci_wait_io();
        ci->fd = sceOpen(htg_ci_fname, htg_ci_open_mode);
        if (ci->fd < 0) {
            htci_call_errfn(0, D_003D99E8);
            htci_free(ci);
            return 0;
        }
        htci_wait_by_fd(ci->fd);
        ci->cached = 0;
    } else {
        ci->cached = 1;
        ci->fd = st.fd;
        ci->fsize = st.size;
    }
    ci->fsct = (ci->fsize + 0x7FF) / 0x800;
    ci->pos = 0;
    ci->buf = 0;
    ci->nsct = 0;
    ci->phase = 0;
    ci->unk8 = 0;
    ci->stat = 0;
    ci->used = 1;
    return ci;
}
