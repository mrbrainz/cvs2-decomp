/* dvci_2F9D60/dvCiLoadFcache ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int tbl; int num; int nrec; int namelen; } DVCI_FLIST;
extern DVCI_FLIST dvg_flist_tbl;
extern char D_003D9788[];
extern char D_003D97B0[];
extern char D_00550240[];
void *memset(void *, int, unsigned int);
int printf(const char *, ...);
void dvci_init_flist(void);
int load_flist(char *, void *);
void dvci_call_errfn(int, char *);
int analysis_flist(void *, void *, int, int);
int search_fstate(void *, int);
int dvCiLoadFcache(char *fname, void *tbl, unsigned int size, int namelen) {
    unsigned int rsize;
    memset(D_00550240, 0, 0x1000);
    if (dvg_flist_tbl.tbl == 0) {
        dvci_init_flist();
    }
    if (fname == 0 || tbl == 0 || size == 0) {
        dvci_init_flist();
        return 0;
    }
    if (load_flist(fname, D_00550240) == 0) {
        printf(D_003D9788, fname);
        dvci_call_errfn(0, D_003D97B0);
        return 0;
    }
    rsize = namelen + 9;
    return (size / rsize) * 8 + search_fstate(tbl, analysis_flist(tbl, D_00550240, size / rsize, namelen)) * (namelen + 1);
}
