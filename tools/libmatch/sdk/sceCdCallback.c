int sceCdSync(int mode);
int DIntr(void);
int EIntr(void);
extern void (*D_003F6980)(int);

void (*sceCdCallback(void (*func)(int)))(int) {
    void (*old_func)(int);

    if (sceCdSync(1)) {
        return 0;
    }
    DIntr();
    old_func = D_003F6980;
    D_003F6980 = func;
    EIntr();
    return old_func;
}
