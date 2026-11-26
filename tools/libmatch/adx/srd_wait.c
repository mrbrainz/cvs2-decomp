typedef int s32;

void srd_wait(void) {
    s32 var_v0;

    var_v0 = 0x8000;
    do {
        var_v0 -= 1;
    } while (var_v0 != 0);
}
