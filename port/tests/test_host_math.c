/* Host unit tests for the flib Math shims (shims/host_math.c) against hand-computed results. */
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef float M[4][4];
void flmatInit(M); void flmatInit33(M); void flmatCopy(M, M); void flmatMul(M, M, M); void flmatMul33(M, M, M);
void flmatMul33_2(M, M); void flmatTranspose(M); void flmatMakeTrans(M, float, float, float);
void flmatSetTrans(M, float, float, float); void flmatMakeScale(M, float, float, float);
void flmatMakeScale33(M, float, float, float); void flmatScaleFactor33(M, float, float, float);
void flmatRotX33(M, float); void flmatRotY33(M, float); void flmatRotZ33(M, float);
void flmatRotXYZ33(M, float, float, float); void flmatSetXYZ33(M, float, float, float);
void flmatMakeLookAt(M, float *, float *, float *); void flmatMakeProjection(M, float, float, float, float);
void flmatMakeViewport(M, int, int, int, int, float, float); void flmatrMakeProjection(int, float, float, float, float);
void flmatrLoad(M, int);
float flvecInnerProduct(float *, float *); void flvecOuterProduct(float *, float *, float *); void flvecNormalize(float *);
void flvecApplyMat(float *, float *, M); void flvecApplyMat33(float *, float *, M);
void flvecApplyMatTrans(float *, float *, M); void flvecrRotTransPers(float *, float *);
float flSin(float); float flCos(float); float flArcTan(float); float flSqrt(float); float flRoundOff(float); float flPow(float, float);
extern M flMATRIX[35], flACRVIEWPORT, flACRVIEWPROJ, flPS2VIEWPORT;
extern float flViewportCX, flViewportCY, flViewportLX, flViewportLY, flViewportDH;
extern unsigned char flPs2State[0x420];

static int fails;
#define PI 3.14159265f
#define NEAR(a, b) near_((a), (b), #a, __LINE__)
static void near_(float a, float b, const char *what, int line) {
    if (fabsf(a - b) > 1e-4f * (1.0f + fabsf(b))) { printf("FAIL line %d: %s = %g, want %g\n", line, what, a, b); fails++; }
}
static void near3(const float *v, float x, float y, float z, int line) {
    near_(v[0], x, "v.x", line); near_(v[1], y, "v.y", line); near_(v[2], z, "v.z", line);
}
static void fill(M m, float v) { int i, j; for (i = 0; i < 4; i++) for (j = 0; j < 4; j++) m[i][j] = v; }

int main(void) {
    M a, b, d, s; float v[4], w[4]; int i, j;

    /* scalars: radians, one-arg atan, RoundOff is identity */
    NEAR(flSin(PI / 2), 1.0f); NEAR(flCos(PI), -1.0f); NEAR(flArcTan(1.0f), PI / 4);
    NEAR(flSqrt(9.0f), 3.0f); NEAR(flRoundOff(2.7f), 2.7f); NEAR(flRoundOff(-1.5f), -1.5f); NEAR(flPow(2, 10), 1024);

    /* identity */
    flmatInit(a);
    for (i = 0; i < 4; i++) for (j = 0; j < 4; j++) NEAR(a[i][j], i == j ? 1.0f : 0.0f);

    /* row vectors, translation in row 3, flmatMul(d, a, b) = a * b (a applied first) */
    flmatMakeTrans(a, 1, 2, 3); flmatMakeScale(b, 2, 2, 2);
    flmatMul(d, a, b);                    /* translate then scale: translation row scaled */
    near3(d[3], 2, 4, 6, __LINE__); NEAR(d[0][0], 2.0f); NEAR(d[3][3], 1.0f);
    v[0] = v[1] = v[2] = v[3] = 1; flvecApplyMat(w, v, d);
    near3(w, 4, 6, 8, __LINE__); NEAR(w[3], 1.0f);
    flmatMul(d, b, a);                    /* scale then translate */
    near3(d[3], 1, 2, 3, __LINE__);
    flmatMul(a, a, b);                    /* aliasing d == a */
    near3(a[3], 2, 4, 6, __LINE__);
    flmatSetTrans(a, 7, 8, 9); near3(a[3], 7, 8, 9, __LINE__);
    flmatCopy(d, a); flmatTranspose(d);
    NEAR(d[0][3], 7.0f); NEAR(d[2][3], 9.0f); NEAR(d[3][0], 0.0f);

    /* rotation composition: (1,0,0) rotated +90 about Z -> (0,1,0); RotZ then translate */
    flmatInit(a); flmatRotZ33(a, PI / 2);
    v[0] = 1; v[1] = 0; v[2] = 0; v[3] = 1; flvecApplyMat33(w, v, a); near3(w, 0, 1, 0, __LINE__);
    flmatMakeTrans(b, 10, 0, 0); flmatMul(d, a, b); flvecApplyMatTrans(w, v, d);
    near3(w, 10, 1, 0, __LINE__);
    flmatInit(a); flmatRotX33(a, PI / 2); v[0] = 0; v[1] = 1; v[2] = 0; flvecApplyMat33(w, v, a); near3(w, 0, 0, 1, __LINE__);
    flmatInit(a); flmatRotY33(a, PI / 2); v[0] = 0; v[1] = 0; v[2] = 1; flvecApplyMat33(w, v, a); near3(w, 1, 0, 0, __LINE__);
    /* SetXYZ33 == RotXYZ33 from identity == Rx * Ry * Rz */
    flmatInit(a); flmatRotXYZ33(a, 0.3f, -1.1f, 2.0f); flmatSetXYZ33(b, 0.3f, -1.1f, 2.0f);
    for (i = 0; i < 3; i++) for (j = 0; j < 3; j++) NEAR(b[i][j], a[i][j]);

    /* 33 variants leave the w column and row 3 alone */
    fill(d, 9); flmatInit(a); flmatRotZ33(a, PI / 2); flmatMakeScale(b, 2, 3, 4);
    flmatMul33(d, a, b);
    near3(d[0], 0, 3, 0, __LINE__); near3(d[1], -2, 0, 0, __LINE__); near3(d[2], 0, 0, 4, __LINE__);
    NEAR(d[0][3], 9.0f); NEAR(d[3][0], 9.0f); NEAR(d[3][3], 9.0f);
    fill(s, 5); flmatInit33(s); NEAR(s[0][3], 5.0f); NEAR(s[3][3], 5.0f); NEAR(s[1][1], 1.0f);
    flmatMakeScale33(s, 2, 1, 1); flmatCopy(d, a);
    flmatMul33_2(d, s);                    /* d = s * d: row 0 scaled */
    near3(d[0], 0, 2, 0, __LINE__); near3(d[1], -1, 0, 0, __LINE__);
    flmatCopy(d, a); flmatScaleFactor33(d, 1, 3, 1); near3(d[1], -3, 0, 0, __LINE__); near3(d[0], 0, 1, 0, __LINE__);

    /* vectors */
    { float x[3] = {1, 0, 0}, y[3] = {0, 1, 0}, z[3], n[3] = {3, 4, 0}, zero[3] = {0, 0, 0};
      flvecOuterProduct(z, x, y); near3(z, 0, 0, 1, __LINE__);
      NEAR(flvecInnerProduct(n, n), 25.0f);
      flvecNormalize(n); near3(n, 0.6f, 0.8f, 0, __LINE__);
      flvecNormalize(zero); near3(zero, 0, 0, 0, __LINE__); }
    fill(d, 0); v[0] = 1; v[1] = 2; v[2] = 3; flvecApplyMatTrans(w, v, d);   /* w == 0 -> zeroed */
    near3(w, 0, 0, 0, __LINE__); NEAR(w[3], 0.0f);

    /* look-at: eye (0,0,5) -> origin, up +Y: identity basis, row 3 = (0,0,-5) */
    { float eye[3] = {0, 0, 5}, at[3] = {0, 0, 0}, up[3] = {0, 2, 0};
      flmatMakeLookAt(d, eye, at, up);
      near3(d[0], 1, 0, 0, __LINE__); near3(d[1], 0, 1, 0, __LINE__); near3(d[2], 0, 0, 1, __LINE__);
      near3(d[3], 0, 0, -5, __LINE__); NEAR(d[3][3], 1.0f);
      v[0] = 0; v[1] = 0; v[2] = 0; flvecApplyMatTrans(w, v, d); near3(w, 0, 0, -5, __LINE__); }

    /* projection n=1 f=100 fov=90deg aspect=1: z=-1 -> +1, z=-100 -> -1, x/y divided by -z */
    flmatMakeProjection(d, 1, 100, PI / 2, 1);
    NEAR(d[0][0], 1.0f); NEAR(d[1][1], 1.0f); NEAR(d[2][3], -1.0f); NEAR(d[3][3], 0.0f);
    NEAR(d[2][2], 101.0f / 99.0f); NEAR(d[3][2], 200.0f / 99.0f);
    v[0] = 0.5f; v[1] = 0.25f; v[2] = -1; flvecApplyMatTrans(w, v, d); near3(w, 0.5f, 0.25f, 1, __LINE__);
    v[2] = -100; flvecApplyMatTrans(w, v, d); near3(w, 0.005f, 0.0025f, -1, __LINE__);
    flmatMakeProjection(d, 1, 100, PI / 2, 2); NEAR(d[0][0], 0.5f);

    /* viewport 640x448, frame mode, depth range 2: GS centre 2048, guard band LX = LY = 2048 */
    { int mode = 1; float r = 2.0f; memcpy(flPs2State, &mode, 4); memcpy(flPs2State + 0x30, &r, 4); }
    flmatMakeViewport(d, 0, 0, 640, 448, 1, 101);
    NEAR(d[0][0], 320.0f / 1.33333302f); NEAR(d[1][1], -224.0f);
    NEAR(d[2][2], -100.0f); NEAR(d[3][0], 2048.0f); NEAR(d[3][1], 2048.0f); NEAR(d[3][2], 1.0f);
    NEAR(flViewportCX, 2048.0f); NEAR(flViewportLX, 2048.0f); NEAR(flViewportLY, 2048.0f);
    NEAR(flACRVIEWPORT[0][0], 240.0f); NEAR(flACRVIEWPORT[1][1], -224.0f);
    NEAR(flACRVIEWPORT[3][0], 320.0f); NEAR(flACRVIEWPORT[3][1], 224.0f); NEAR(flACRVIEWPORT[2][2], 100.0f);
    NEAR(flPS2VIEWPORT[0][0], 1024.0f); NEAR(flPS2VIEWPORT[3][0], 2048.0f); NEAR(flPS2VIEWPORT[3][2], 1.0f);
    { int mode = 0; memcpy(flPs2State, &mode, 4); }  /* field mode halves y and h */
    flmatMakeViewport(d, 0, 0, 640, 448, 1, 101);
    NEAR(d[1][1], -112.0f); NEAR(d[3][1], 112.0f + 2048 - 224); NEAR(flViewportDH, 224.0f);
    NEAR(flACRVIEWPORT[1][1], -224.0f);

    /* RotTransPers: world[0] * flMATRIX[33] * flACRVIEWPROJ, divided by w */
    flmatInit(flMATRIX[0]); flmatMakeTrans(flMATRIX[33], 0, 0, -1);
    flmatMakeProjection(flACRVIEWPROJ, 1, 100, PI / 2, 1);
    v[0] = 0.5f; v[1] = 0.25f; v[2] = -1; flvecrRotTransPers(w, v);   /* z = -2 after translate */
    near3(w, 0.25f, 0.125f, (-2 * 101.0f / 99 + 200.0f / 99) / 2, __LINE__); NEAR(w[3], 2.0f);
    /* flmatrMakeProjection writes flMATRIX[idx] and rebuilds ACRVIEWPROJ = flMATRIX[32] * ACRVIEWPORT */
    flmatMakeTrans(flMATRIX[32], 1, 0, 0);
    flmatrMakeProjection(34, 1, 100, PI / 2, 1); flmatrLoad(d, 34);
    NEAR(d[2][3], -1.0f); NEAR(flACRVIEWPROJ[3][0], 320.0f + 240.0f);

    printf(fails ? "%d math FAILED\n" : "all host math tests passed\n", fails);
    return fails != 0;
}
