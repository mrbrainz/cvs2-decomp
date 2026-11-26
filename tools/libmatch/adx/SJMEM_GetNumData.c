typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

typedef struct {
    char pad_0[0xC];
    s32 f_c;
    char pad_1[0x10];
    s32 f_20;
} ARG0_T;
s32 SJMEM_GetNumData(ARG0_T *arg0, s32 arg1) {
    M2C_UNK (*temp_v0)(s32, M2C_UNK);

    if (arg1 == 1) {
        return arg0->f_c;
    }
    if (arg1 != 0) {
        temp_v0 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0x1C);
        if (temp_v0 != NULL) {
            temp_v0(arg0->f_20, -3);
        }
    }
    return 0;
}
