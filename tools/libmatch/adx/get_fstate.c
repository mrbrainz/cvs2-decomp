/* htci_2FB1D0/get_fstate ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    int ofst;
    int size;
} FSTATE;
typedef struct {
    char *buf;
    int unk4;
    int nmax;
    int namelen;
} FLIST_TBL;
extern int htci_stricmp(const char *, const char *);
extern FLIST_TBL htg_flist_tbl;

void get_fstate(FSTATE *st, const char *fname, char *buf, int n) {
    int i;
    FSTATE *p;

    for (i = 0; i < n; i++) {
        p = (FSTATE *)buf + i;
        if (htci_stricmp(fname, buf + (htg_flist_tbl.nmax * 8 + (htg_flist_tbl.namelen * i + i))) == 0) {
            st->ofst = p->ofst;
            st->size = p->size;
            return;
        }
    }
    st->ofst = 0;
    st->size = 0;
}
