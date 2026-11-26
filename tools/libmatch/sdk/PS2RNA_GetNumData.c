typedef int s32;
typedef unsigned int u32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

typedef struct {
    char pad_0[0x8];
    void * f_8;
} ARG0_T;
u32 PS2RNA_GetNumData(ARG0_T *arg0) {
    void **temp_a0;

    temp_a0 = M2C_FIELD(arg0->f_8, void ***, 8);
    return (u32) (0x4000 - M2C_FIELD(*temp_a0, s32 (**)(void **, M2C_UNK), 0x24)(temp_a0, 0)) >> 1;
}
