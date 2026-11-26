typedef int s32;

typedef struct {
    char pad_0[0xC];
    s32 f_c;
    s32 f_10;
    char pad_1[0x4];
    s32 f_18;
} ARG0_T;
void SJMEM_Reset(ARG0_T *arg0) {
    arg0->f_10 = 0;
    arg0->f_c = (s32) arg0->f_18;
}
