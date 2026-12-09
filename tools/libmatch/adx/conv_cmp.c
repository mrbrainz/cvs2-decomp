/* dvci_2F9D60/conv_cmp ee-gcc2.9-991111 -O2 -G0 */
char conv_cmp(char c) {
    char r = c;
    if (c >= 'a' && c <= 'z') r = c - 0x20;
    if (c == '\\') r = '/';
    return r;
}
