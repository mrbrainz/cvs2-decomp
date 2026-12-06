/* P15: VFPU-accelerated flmat* / flvec* wrappers matching host_math.c conventions.
 * Row-major float[4][4], row vectors v' = v * M.
 * All VFPU kernels take pointer/int args only (o32 <-> EABI32 ABI safe). */
#ifndef PSP_MATH_VFPU_H
#define PSP_MATH_VFPU_H

#ifdef __cplusplus
extern "C" {
#endif

typedef float PSP_FMATRIX[4][4];

void psp_flmatMul(PSP_FMATRIX d, PSP_FMATRIX a, PSP_FMATRIX b);
void psp_flmatMul33(PSP_FMATRIX d, PSP_FMATRIX a, PSP_FMATRIX b);
void psp_flmatMul33_2(PSP_FMATRIX m, PSP_FMATRIX a);
void psp_flmatTranspose(PSP_FMATRIX m);
void psp_flmatMakeLookAt(PSP_FMATRIX m, float *eye, float *at, float *up);

float psp_flvecInnerProduct(float *a, float *b);
void psp_flvecOuterProduct(float *d, float *a, float *b);
void psp_flvecNormalize(float *v);
void psp_flvecApplyMat(float *d, float *v, PSP_FMATRIX m);
void psp_flvecApplyMat33(float *d, float *v, PSP_FMATRIX m);
void psp_flvecApplyMatTrans(float *d, float *v, PSP_FMATRIX m);

#ifdef __cplusplus
}
#endif

#endif /* PSP_MATH_VFPU_H */
