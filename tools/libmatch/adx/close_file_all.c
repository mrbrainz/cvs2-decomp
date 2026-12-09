/* htci_2FB1D0/close_file_all ee-gcc2.9-991111 -O2 -G0 */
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

extern const char D_003D9B28[];
extern const char D_003D9B50[];
extern const char D_003D9B70[];

int close_file_all(void) {
    char path[256];
    FSTATE *tbl;
    FSTATE *st;
    char *name;
    unsigned int num;
    unsigned int i;
    int cnt = 0;

    tbl = htg_flist_tbl.tbl;
    if (tbl == 0) {
        return 0;
    }
    num = htg_flist_tbl.num;
    for (i = 0; i < num; i++) {
        st = tbl + i;
        name = (char *)tbl + (htg_flist_tbl.nrec * 8 + (htg_flist_tbl.namelen * i + i));
        htci_conv_fname(name, path);
        if (name[0] != 0) {
            if (sceClose(st->fd) < 0) {
                printf(D_003D9B28, path);
            } else {
                cnt++;
                printf(D_003D9B50, path);
            }
        }
    }
    printf(D_003D9B70, cnt);
    htci_init_flist();
    return 1;
}
