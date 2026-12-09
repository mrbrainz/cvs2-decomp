/* htci_2FB1D0/analysis_flist_002FB4B0 ee-gcc2.9-991111 -O2 -G0 */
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

int analysis_flist_002FB4B0(FSTATE *tbl, char *buf, int nrec, int namelen) {
    int start = 0;
    int pos = 0;
    int cnt = 0;
    int len;

    for (; buf[pos] != 0; pos++) {
        if (buf[pos] == '\\') {
            buf[pos] = '/';
        }
        if (buf[pos] == '\n' || buf[pos] == 0) {
            len = pos - start;
            if (buf[pos - 1] == '\r') {
                buf[pos - 1] = 0;
            }
            memcpy((char *)tbl + (nrec * 8 + (namelen * cnt + cnt)), buf + start, len);
            cnt++;
            start = pos + 1;
            if (cnt == nrec) {
                break;
            }
        }
    }
    if (htg_flist_tbl.tbl == 0) {
        htg_flist_tbl.tbl = tbl;
        htg_flist_tbl.namelen = namelen;
        htg_flist_tbl.nrec = nrec;
        htg_flist_tbl.num = cnt;
    }
    return cnt;
}
