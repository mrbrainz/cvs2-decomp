/* dvci_2F9568/dvci_to_large_to_yen ee-gcc2.9-991111 -O2 -G0 */
unsigned int strlen(const char *);

void dvci_to_large_to_yen(char *s)
{
    unsigned int i;
    unsigned int len;

    len = strlen(s);
    for (i = 0; i < len; i++) {
        if (s[i] == '/') {
            s[i] = '\\';
        }
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] -= 0x20;
        }
    }
}
