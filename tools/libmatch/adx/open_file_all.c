/* htci_2FB1D0/open_file_all ee-gcc2.9-991111 -O2 -G0 */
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

extern const char D_003D9A98[];
extern const char D_003D9AC0[];
extern const char D_003D9AE0[];
extern const char D_003D9AF8[];

int open_file_all(FSTATE *tbl, int num) {
    char path[256];
    FSTATE *st;
    char *name;
    int fd;
    int i;
    int nerr = 0;
    int cnt = 0;

    memset(path, 0, sizeof(path));
    if (num > 13) {
        num = 13;
    }
    for (i = 0; i < num; i++) {
        st = tbl + i;
        name = (char *)tbl + (htg_flist_tbl.nrec * 8 + (htg_flist_tbl.namelen * i + i));
        htci_conv_fname(name, path);
        if (name[0] != 0) {
            fd = sceOpen(path, 1);
            if (fd < 0) {
                printf(D_003D9A98, path);
                nerr++;
            } else {
                st->fd = fd;
                st->size = htci_get_fsize_opened(fd);
                cnt++;
                printf(D_003D9AC0, name);
                sceClose(fd);
                htci_wait_by_fd(sceOpen(path, htg_ci_open_mode));
            }
        }
    }
    printf(D_003D9AE0, cnt);
    if (nerr > 0) {
        printf(D_003D9AF8, 10);
    }
    return cnt;
}
