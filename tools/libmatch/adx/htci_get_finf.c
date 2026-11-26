/* htci_2FB1D0/htci_get_finf — ee-gcc2.9-991111 -O2 -G0 */
typedef struct { void *top; int num; } FList;
extern FList htg_flist_tbl;
int get_fstate(int *, char *, void *, int);
void htci_get_finf(char *fname, int *finf) {
    finf[0] = 0;
    finf[1] = 0;
    if (htg_flist_tbl.top == 0) return;
    get_fstate(finf, fname, htg_flist_tbl.top, htg_flist_tbl.num);
}
