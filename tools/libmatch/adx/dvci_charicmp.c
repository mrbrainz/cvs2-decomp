/* dvci_2F9D60/dvci_charicmp ee-gcc2.9-991111 -O2 -G0 */
char conv_cmp(char c);
int dvci_charicmp(char a, char b) {
    if (conv_cmp(a) == conv_cmp(b)) return 0;
    return -1;
}
