/* dvci_2F9D60/dvCiIsExistFcache ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int fp; int size; int pad[10]; } DVCI_FSTATE;
void dvci_get_fstate(char *fname, DVCI_FSTATE *st);
int dvCiIsExistFcache(char *fname) {
    DVCI_FSTATE st;
    dvci_get_fstate(fname, &st);
    return st.fp != 0;
}
