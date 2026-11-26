extern char * volatile dvg_ci_build;
extern void *dvg_ci_vtbl;
void dvCiSetRootDir(char *);

void *dvCiGetInterface(void) {
    (void)dvg_ci_build;
    dvCiSetRootDir(0);
    return &dvg_ci_vtbl;
}
