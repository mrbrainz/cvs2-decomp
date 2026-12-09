/* dvci_2F9D60/dvci_get_fstate ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int fp; int size; } DVCI_FSTATE;
typedef struct { void * tbl; int num; int a; int b; } DVCI_FLIST;
extern DVCI_FLIST dvg_flist_tbl;
extern char D_003D9758[];
extern char D_003D9760[];
int strcmp(const char *, const char *);
int printf(const char *, ...);
void get_fp_from_fname(DVCI_FSTATE *, char *, void *, int);
void dvci_get_fstate(char *fname, DVCI_FSTATE *st) {
    void * tbl;
    if (strcmp(D_003D9758, fname) == 0) {
        st->fp = 0;
        st->size = 0x7FFFFFFF;
        printf(D_003D9760, '.');
        return;
    }
    st->fp = 0;
    tbl = dvg_flist_tbl.tbl;
    st->size = 0;
    if (tbl == 0) return;
    get_fp_from_fname(st, fname, tbl, dvg_flist_tbl.num);
}
