/* htci_2FB1D0/htCiIsExistFcache ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    int ofst;
    int size;
} FSTATE;
extern void htci_get_finf(const char *fname, FSTATE *st);

int htCiIsExistFcache(const char *fname) {
    FSTATE st;

    htci_get_finf(fname, &st);
    return st.size != 0;
}
