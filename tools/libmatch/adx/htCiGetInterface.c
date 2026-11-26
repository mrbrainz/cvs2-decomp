extern char * volatile htci_build;
extern void *htci_vtbl;
void htCiSetRootDir(char *);
void htCiSetAccessName(char *);

void *htCiGetInterface(void) {
    (void)htci_build;
    htCiSetRootDir(0);
    htCiSetAccessName(0);
    return &htci_vtbl;
}
