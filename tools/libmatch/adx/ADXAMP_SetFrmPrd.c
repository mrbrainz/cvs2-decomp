/* adxamp/ADXAMP_SetFrmPrd — ee-gcc2.9-991111 -O2 -G0 -Wa,-mips4 */
typedef float f32;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

void ADXAMP_SetFrmPrd(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0x28) = fparg0;
}
