void *memset(void *s, int c, unsigned int n);

void htci_free(void *p) {
    memset(p, 0, 0x24);
}
