/* htci_2FB1D0/htci_load_flist ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int fd; int size; } FSTATE;
typedef struct { FSTATE *tbl; unsigned int num; int nrec; int namelen; } FLIST_TBL;
extern FLIST_TBL htg_flist_tbl;
extern int htg_ci_open_mode;
int printf(const char *, ...);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void htci_conv_fname(const char *, char *);
int htci_get_fsize_opened(int);
int htci_wait_by_fd(int);
void htci_init_flist(void);
int sceOpen(const char *, int, ...);
int sceClose(int);
int sceLseek(int, int, int);
int sceRead(int, void *, int);

int htci_load_flist(const char *fname, void *buf) {
    char path[256];
    int fd;
    int size;

    memset(path, 0, sizeof(path));
    htci_conv_fname(fname, path);
    fd = sceOpen(path, 1);
    if (fd < 0) {
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    if (size < 0) {
        return 0;
    }
    if (sceLseek(fd, 0, 0) < 0) {
        return 0;
    }
    if (size > 0x1000) {
        size = 0x1000;
    }
    if (sceRead(fd, buf, size) < 0) {
        sceClose(fd);
        return 0;
    }
    sceClose(fd);
    return 1;
}
