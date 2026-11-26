typedef int s32;

void adxf_wait_1ms(void) {
    s32 var_v0;

    var_v0 = 0xC350;
    do {
        var_v0 -= 1;
    } while (var_v0 != 0);
}
