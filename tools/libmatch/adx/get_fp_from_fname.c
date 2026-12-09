/* dvci_2F9D60/get_fp_from_fname ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int fp; int size; } DVCI_FSTATE;
typedef struct { DVCI_FSTATE *tbl; int num; int nrec; int namelen; } DVCI_FLIST;
extern DVCI_FLIST dvg_flist_tbl;
int dvci_stricmp(char *a, char *b);
void get_fp_from_fname(DVCI_FSTATE *st, char *fname, DVCI_FSTATE *tbl, int num) {
    int i;
    DVCI_FSTATE *ent;
    for (i = 0; i < num; i++) {
        ent = &tbl[i];
        if (dvci_stricmp(fname, (char *)tbl + (dvg_flist_tbl.nrec * 8 + (dvg_flist_tbl.namelen * i + i))) == 0) {
            st->fp = ent->fp;
            st->size = ent->size;
            return;
        }
    }
    st->fp = 0;
    st->size = 0;
}
