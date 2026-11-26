typedef int s32;

typedef struct {
    char pad_0[0xC];
    s32 f_c;
    char pad_1[0x4];
    s32 f_14;
    s32 f_18;
    s32 f_1c;
    s32 f_20;
    s32 f_24;
} ARG0_T;
s32 ADXPD_EntryMono(ARG0_T *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0->f_c == 0) {
        arg0->f_18 = arg1;
        arg0->f_14 = 1;
        arg0->f_1c = arg2;
        arg0->f_20 = arg3;
        arg0->f_24 = 0;
        return 1;
    }
    return 0;
}
