/* htci_2FA770/htCiGetFileSize ee-gcc2.9-991111 -O2 -G0 */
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
} FSTATE;
extern HTCI_OBJ htg_ci_obj[13];
void htci_call_errfn(void *, const char *);
void htci_get_finf(const char *, FSTATE *);
void htci_conv_fname(const char *, char *);
void htci_wait_io(void);
void htci_wait_by_fd(int);
int printf(const char *, ...);
int sceOpen(const char *, int);
int sceLseek(int, int, int);
int sceClose(int);
extern char htg_ci_fname[];
extern const char D_003D9840[], D_003D9870[], D_003D9898[], D_003D98B8[], D_003D98E0[], D_003D9910[];

int htCiGetFileSize(const char *fname)
{
    FSTATE st;
    int fd, size;

    if (fname == 0) {
        htci_call_errfn(0, D_003D9840);
        return 0;
    }
    htci_get_finf(fname, &st);
    htci_conv_fname(fname, htg_ci_fname);
    if (st.size == 0) {
        htci_wait_io();
        printf(D_003D9870, fname);
        fd = sceOpen(htg_ci_fname, 1);
        if (fd < 0) {
            printf(D_003D9898, htg_ci_fname);
            htci_call_errfn(0, D_003D98B8);
            return 0;
        }
        htci_wait_by_fd(fd);
        size = sceLseek(fd, 0, 2);
        if (size < 0) {
            htci_call_errfn(0, D_003D98E0);
            sceClose(fd);
            return 0;
        }
        htci_wait_by_fd(fd);
        if (sceClose(fd) < 0) {
            htci_call_errfn(0, D_003D9910);
            return 0;
        }
    } else {
        size = st.size;
    }
    return size;
}
