/* htci_2FB1D0/htCiLoadFcache ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned int size_t;
extern void *memset(void *, int, size_t);
extern int printf(const char *, ...);
extern void htci_init_flist(void);
extern void htci_wait_io(void);
extern void close_file_all(void);
extern int htci_load_flist(const char *, char *);
extern void htci_call_errfn(void *, const char *);
extern int analysis_flist_002FB4B0(void *, char *, unsigned int, int);
extern int open_file_all(void *, int);
extern const char D_003D9B88[];
extern const char D_003D9BB0[];
extern char D_00551240[0x1000];
extern void *htg_flist_tbl;

int htCiLoadFcache(const char *flist, void *buf, unsigned int size, int namelen) {
    int n;

    memset(D_00551240, 0, 0x1000);
    if (htg_flist_tbl == 0) {
        htci_init_flist();
    }
    htci_wait_io();
    close_file_all();
    if (flist == 0 || buf == 0 || size == 0) {
        return 0;
    }
    if (htci_load_flist(flist, D_00551240) == 0) {
        printf(D_003D9B88, flist);
        htci_call_errfn(0, D_003D9BB0);
        return 0;
    }
    n = analysis_flist_002FB4B0(buf, D_00551240, size / (namelen + 9), namelen);
    n = open_file_all(buf, n);
    return size / (namelen + 9) * 8 + n * (namelen + 1);
}
