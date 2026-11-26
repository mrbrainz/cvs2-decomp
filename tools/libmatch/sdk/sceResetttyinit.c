typedef int s32;

extern s32 ttyinit;

void sceResetttyinit(void) {
    ttyinit = 0;
}
