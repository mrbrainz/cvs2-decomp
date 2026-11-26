typedef int s32;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

typedef struct {
    char pad_0[0x10];
    s32 f_10;
} ARG0_T;
void _change_addr(ARG0_T *arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 8) = (s32) arg0->f_10;
}
