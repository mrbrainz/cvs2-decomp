/* htci_2FB1D0/htci_charicmp ee-gcc2.9-991111 -O2 -G0 */
extern signed char conv_cmp_002FB3A8(signed char c);

int htci_charicmp(signed char a, signed char b) {
    if (conv_cmp_002FB3A8(a) == conv_cmp_002FB3A8(b)) {
        return 0;
    }
    return -1;
}
