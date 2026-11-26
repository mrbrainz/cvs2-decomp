/* scevu0applymatrix/sceVu0RotMatrix — ee-gcc2.9-991111 -O2 -G0 -Wa,-mips4 */
typedef int s32;
typedef float f32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

M2C_UNK sceVu0RotMatrixX(s32, s32, f32);            /* extern */
M2C_UNK sceVu0RotMatrixY(s32, s32, f32);            /* extern */
M2C_UNK sceVu0RotMatrixZ(f32);                      /* extern */

void sceVu0RotMatrix(s32 arg0, s32 unused_arg1, void *arg2) {
    sceVu0RotMatrixZ(M2C_FIELD(arg2, f32 *, 8));
    sceVu0RotMatrixY(arg0, arg0, M2C_FIELD(arg2, f32 *, 4));
    sceVu0RotMatrixX(arg0, arg0, M2C_FIELD(arg2, f32 *, 0));
}
