/* htci_2FB1D0/htci_is_inc_colon ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned int size_t;
extern size_t strlen(const char *);

int htci_is_inc_colon(const char *fname) {
    unsigned int len;
    unsigned int i;

    len = strlen(fname);
    len = (len > 16) ? 16 : len;
    for (i = 0; i < len; i++) {
        if (fname[i] == ':') {
            return 1;
        }
    }
    return 0;
}
