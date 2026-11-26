typedef int s32;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

typedef struct {
    void * f_0;
    s32 f_4;
} ARG0_T;
s32 sceSifCheckStatRpc(ARG0_T *arg0) {
    void *temp_a1;

    temp_a1 = arg0->f_0;
    if ((temp_a1 == NULL) || (arg0->f_4 != M2C_FIELD(temp_a1, s32 *, 0x18)) || !(M2C_FIELD(temp_a1, s32 *, 0x10) & 1)) {
        return 0;
    }
    return 1;
}
