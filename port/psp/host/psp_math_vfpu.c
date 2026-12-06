/* P15: VFPU-accelerated flmat* / flvec* wrappers matching host_math.c conventions.
 * Requires THREAD_ATTR_VFPU on the calling thread. */
#include "psp_math_vfpu.h"

/* Low-level VFPU kernels in psp_vfpu.S (assembled by psp-gcc). */
void vfpu_mat_mul(float out[16], const float a[16], const float b[16]);
void vfpu_mat_mul33(float out[16], const float a[16], const float b[16]);
void vfpu_mat_transpose(float m[16]);
void vfpu_vec_dot(float *out, const float a[3], const float b[3]);
void vfpu_vec_cross(float out[3], const float a[3], const float b[3]);
void vfpu_vec_normalize(float v[3]);
void vfpu_vec_apply_mat(float out[4], const float v[4], const float m[16]);
void vfpu_vec_apply_mat33(float out[3], const float v[3], const float m[16]);
void vfpu_vec_apply_mat_trans(float out[4], const float v[3], const float m[16]);

void psp_flmatMul(PSP_FMATRIX d, PSP_FMATRIX a, PSP_FMATRIX b)
{
    vfpu_mat_mul(&d[0][0], &a[0][0], &b[0][0]);
}

void psp_flmatMul33(PSP_FMATRIX d, PSP_FMATRIX a, PSP_FMATRIX b)
{
    vfpu_mat_mul33(&d[0][0], &a[0][0], &b[0][0]);
}

void psp_flmatMul33_2(PSP_FMATRIX m, PSP_FMATRIX a)
{
    vfpu_mat_mul33(&m[0][0], &a[0][0], &m[0][0]);
}

void psp_flmatTranspose(PSP_FMATRIX m)
{
    vfpu_mat_transpose(&m[0][0]);
}

float psp_flvecInnerProduct(float *a, float *b)
{
    float out;
    vfpu_vec_dot(&out, a, b);
    return out;
}

void psp_flvecOuterProduct(float *d, float *a, float *b)
{
    vfpu_vec_cross(d, a, b);
}

void psp_flvecNormalize(float *v)
{
    vfpu_vec_normalize(v);
}

void psp_flvecApplyMat(float *d, float *v, PSP_FMATRIX m)
{
    vfpu_vec_apply_mat(d, v, &m[0][0]);
}

void psp_flvecApplyMat33(float *d, float *v, PSP_FMATRIX m)
{
    vfpu_vec_apply_mat33(d, v, &m[0][0]);
}

void psp_flvecApplyMatTrans(float *d, float *v, PSP_FMATRIX m)
{
    vfpu_vec_apply_mat_trans(d, v, &m[0][0]);
}

void psp_flmatMakeLookAt(PSP_FMATRIX m, float *eye, float *at, float *up)
{
    float x[3], y[3], z[3], u[3];
    z[0] = -(at[0] - eye[0]);
    z[1] = -(at[1] - eye[1]);
    z[2] = -(at[2] - eye[2]);
    u[0] = up[0];
    u[1] = up[1];
    u[2] = up[2];
    psp_flvecNormalize(z);
    psp_flvecNormalize(u);
    psp_flvecOuterProduct(x, u, z);
    psp_flvecNormalize(x);
    psp_flvecOuterProduct(y, z, x);
    m[0][0] = x[0]; m[1][0] = x[1]; m[2][0] = x[2];
    m[0][1] = y[0]; m[1][1] = y[1]; m[2][1] = y[2];
    m[0][2] = z[0]; m[1][2] = z[1]; m[2][2] = z[2];
    m[0][3] = m[1][3] = m[2][3] = 0.0f;
    m[3][0] = -psp_flvecInnerProduct(eye, x);
    m[3][1] = -psp_flvecInnerProduct(eye, y);
    m[3][2] = -psp_flvecInnerProduct(eye, z);
    m[3][3] = 1.0f;
}
