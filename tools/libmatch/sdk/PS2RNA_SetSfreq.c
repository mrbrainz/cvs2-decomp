typedef int s32;

typedef struct {
    char pad_0[0x28];
    s32 f_28;
} ARG0_T;
void PS2RNA_SetSfreq(ARG0_T *arg0, s32 arg1) {
    arg0->f_28 = arg1;
}
