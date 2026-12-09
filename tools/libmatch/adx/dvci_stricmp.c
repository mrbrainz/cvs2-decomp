/* dvci_2F9D60/dvci_stricmp ee-gcc2.9-991111 -O2 -G0 */
int strlen(const char *);
int dvci_charicmp(char a, char b);
int dvci_stricmp(char *a, char *b) {
    int len, i;
    len = strlen(a);
    if (len != strlen(b)) return -1;
    for (i = 0; i < len; i++) {
        if (dvci_charicmp(a[i], b[i]) != 0) return -1;
    }
    return 0;
}
