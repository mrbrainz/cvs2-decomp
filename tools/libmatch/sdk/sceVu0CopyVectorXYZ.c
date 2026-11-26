typedef float f32;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

typedef struct {
    f32 f_0;
    f32 f_4;
    f32 f_8;
} ARG0_T;
void sceVu0CopyVectorXYZ(ARG0_T *arg0, void *arg1) {
    arg0->f_0 = (f32) M2C_FIELD(arg1, f32 *, 0);
    arg0->f_4 = (f32) M2C_FIELD(arg1, f32 *, 4);
    arg0->f_8 = (f32) M2C_FIELD(arg1, f32 *, 8);
}
