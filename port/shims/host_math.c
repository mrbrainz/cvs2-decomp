/*
 * flib Math group (flmatmul33 TU), ported from asm/nonmatchings/flmatmul33/ (all .s files). Single precision throughout
 * (the PS2 code is FPU .s / VU0 macro mode).
 *
 * Conventions (see port/FLIB.md "Math"):
 *   - FMATRIX = float[4][4], row-major, ROW vectors: v' = v * M. Translation is row 3 (+0x30..0x38).
 *   - flmatMul(d, a, b): d = a * b (apply a, then b). d may alias a or b.
 *   - *33 variants read/write only the upper-left 3x3; the w column and row 3 of the destination are left as-is.
 *   - flvecApplyMat(d, v4, m): d = v * m (xyzw). flvecApplyMat33(d, v3, m): xyz * 3x3.
 *   - flvecApplyMatTrans(d, v3, m): (x,y,z,1) * m, then xyz *= 1/w (w kept); w == 0 -> d = 0.
 *   - Angles are radians; flSin/Cos/Tan/ArcTan/Pow jump straight to sinf/cosf/tanf/atanf/powf.
 */
#include <math.h>
#include <string.h>
#include <stdint.h>

typedef float FMATRIX[4][4];
typedef float FVECTOR[4];

/* flib globals (asm/data on the PS2; owned by this shim on the host). */
FMATRIX flMATRIX[35];               /* [32] = view (0x800), [33] = 0x840, [34] = projection (0x880) */
FMATRIX flPS2VIEWPORT, flACRVIEWPORT, flPS2VIEWPROJ, flACRVIEWPROJ, flPS2CLIPPROJ;
float flViewportCX, flViewportCY, flViewportDX, flViewportDY, flViewportDW, flViewportDH;
float flViewportLX, flViewportLY;
int flWidth = 640, flHeight = 448;
/* flPs2State (0x420 bytes): +0x00 int frame mode (0 = field: y/h halved), +0x30 float depth range. */
unsigned char flPs2State[0x420] __attribute__((aligned(16)));

#define PS2_ASPECT 1.33333302f      /* 0x3FAAAAA8 */

static int state_i(int off) { int v; memcpy(&v, flPs2State + off, 4); return v; }
static float state_f(int off) { float v; memcpy(&v, flPs2State + off, 4); return v; }

void flPS2SendRenderState_SCISSOR();

/* ---- scalar ---- */
float flSin(float x) { return sinf(x); }
float flCos(float x) { return cosf(x); }
float flTan(float x) { return tanf(x); }
float flArcTan(float x) { return atanf(x); }          /* one argument: j atanf */
float flPow(float x, float y) { return powf(x, y); }
float flSqrt(float x) { return sqrtf(x); }            /* VU0 vsqrt */
float flRoundOff(float x) { return x; }               /* identity in the asm: jr ra; mov.s f0, f12 */
void flSinCos(float a, float *s, float *c) { *s = sinf(a); *c = cosf(a); }

/* ---- 4x4 ---- */
void flmatCopy(FMATRIX d, FMATRIX s) { memmove(d, s, sizeof(FMATRIX)); }
void flmatInit(FMATRIX m) {
    memset(m, 0, sizeof(FMATRIX));
    m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
}
void flmatMul(FMATRIX d, FMATRIX a, FMATRIX b) {
    FMATRIX r; int i, j;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            r[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + a[i][3] * b[3][j];
    memcpy(d, r, sizeof r);
}
void flmatTranspose(FMATRIX m) {
    int i, j; float t;
    for (i = 0; i < 4; i++)
        for (j = i + 1; j < 4; j++) { t = m[i][j]; m[i][j] = m[j][i]; m[j][i] = t; }
}
void flmatMakeTrans(FMATRIX m, float x, float y, float z) {
    flmatInit(m); m[3][0] = x; m[3][1] = y; m[3][2] = z;
}
void flmatSetTrans(FMATRIX m, float x, float y, float z) { m[3][0] = x; m[3][1] = y; m[3][2] = z; }
void flmatMakeScale(FMATRIX m, float x, float y, float z) {
    flmatInit(m); m[0][0] = x; m[1][1] = y; m[2][2] = z;
}
void flmatrLoad(FMATRIX d, int idx) { flmatCopy(d, flMATRIX[idx]); }

/* ---- 3x3 ---- */
void flmatInit33(FMATRIX m) {
    int i, j;
    for (i = 0; i < 3; i++) for (j = 0; j < 3; j++) m[i][j] = i == j ? 1.0f : 0.0f;
}
void flmatMakeScale33(FMATRIX m, float x, float y, float z) {
    flmatInit33(m); m[0][0] = x; m[1][1] = y; m[2][2] = z;
}
void flmatMul33(FMATRIX d, FMATRIX a, FMATRIX b) {
    float r[3][3]; int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++) r[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j];
    for (i = 0; i < 3; i++) for (j = 0; j < 3; j++) d[i][j] = r[i][j];
}
/* m = a * m (3x3). */
void flmatMul33_2(FMATRIX m, FMATRIX a) { flmatMul33(m, a, m); }
/* Scales rows: m = S * m. */
void flmatScaleFactor33(FMATRIX m, float x, float y, float z) {
    FMATRIX s; flmatMakeScale33(s, x, y, z); flmatMul33_2(m, s);
}
/* Rot*33(m, a): m = m * R, per row. */
void flmatRotX33(FMATRIX m, float a) {
    float s, c, y, z; int i; flSinCos(a, &s, &c);
    for (i = 0; i < 3; i++) { y = m[i][1]; z = m[i][2]; m[i][1] = c * y - s * z; m[i][2] = s * y + c * z; }
}
void flmatRotY33(FMATRIX m, float a) {
    float s, c, x, z; int i; flSinCos(a, &s, &c);
    for (i = 0; i < 3; i++) { x = m[i][0]; z = m[i][2]; m[i][0] = c * x + s * z; m[i][2] = -s * x + c * z; }
}
void flmatRotZ33(FMATRIX m, float a) {
    float s, c, x, y; int i; flSinCos(a, &s, &c);
    for (i = 0; i < 3; i++) { x = m[i][0]; y = m[i][1]; m[i][0] = c * x - s * y; m[i][1] = s * x + c * y; }
}
void flmatRotXYZ33(FMATRIX m, float x, float y, float z) { flmatRotX33(m, x); flmatRotY33(m, y); flmatRotZ33(m, z); }
/* Sets the 3x3 to Rz(z) * Ry(y) * Rx(x) in the row-vector convention of Rot*33. */
void flmatSetXYZ33(FMATRIX m, float x, float y, float z) {
    float sx = sinf(x), cx = cosf(x), sy = sinf(y), cy = cosf(y), sz = sinf(z), cz = cosf(z);
    m[0][0] = cz * cy;                  m[0][1] = sz * cy;                  m[0][2] = -sy;
    m[1][0] = -sz * cx + sx * sy * cz;  m[1][1] = sx * sy * sz + cz * cx;   m[1][2] = sx * cy;
    m[2][0] = sx * sz + cx * sy * cz;   m[2][1] = -sx * cz + cx * sy * sz;  m[2][2] = cy * cx;
}

/* ---- vectors ---- */
float flvecInnerProduct(float *a, float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
void flvecOuterProduct(float *d, float *a, float *b) {
    float x = a[1] * b[2] - a[2] * b[1], y = a[2] * b[0] - a[0] * b[2], z = a[0] * b[1] - a[1] * b[0];
    d[0] = x; d[1] = y; d[2] = z;
}
/* VU0 vrsqrt of 0 gives +max, times 0 -> 0: a zero vector stays zero. */
void flvecNormalize(float *v) {
    float l = v[0] * v[0] + v[1] * v[1] + v[2] * v[2], q;
    if (l == 0.0f) return;
    q = 1.0f / sqrtf(l);
    v[0] *= q; v[1] *= q; v[2] *= q;
}
void flvecApplyMat(float *d, float *v, FMATRIX m) {
    float r[4]; int j;
    for (j = 0; j < 4; j++) r[j] = v[0] * m[0][j] + v[1] * m[1][j] + v[2] * m[2][j] + v[3] * m[3][j];
    memcpy(d, r, sizeof r);
}
void flvecApplyMat33(float *d, float *v, FMATRIX m) {
    float r[3]; int j;
    for (j = 0; j < 3; j++) r[j] = v[0] * m[0][j] + v[1] * m[1][j] + v[2] * m[2][j];
    memcpy(d, r, sizeof r);
}
void flvecApplyMatTrans(float *d, float *v, FMATRIX m) {
    float t[4] = { v[0], v[1], v[2], 1.0f }, q;
    flvecApplyMat(d, t, m);
    if (d[3] == 0.0f) { d[0] = d[1] = d[2] = d[3] = 0.0f; return; }
    q = 1.0f / d[3];
    d[0] *= q; d[1] *= q; d[2] *= q;
}
/* d = (x,y,z,1) * world[0] * flMATRIX[33] * flACRVIEWPROJ, perspective-divided (xyz / w). */
void flvecrRotTransPers(float *d, float *v) {
    FMATRIX t;
    flmatMul(t, flMATRIX[0], flMATRIX[33]);
    flmatMul(t, t, flACRVIEWPROJ);
    flvecApplyMatTrans(d, v, t);
}

/* ---- camera / projection / viewport ---- */
/* View matrix: z = normalize(eye - at), x = normalize(up x z), y = z x x; basis in columns, row 3 = -eye.basis. */
void flmatMakeLookAt(FMATRIX m, float *eye, float *at, float *up) {
    float x[3], y[3], z[3], u[3];
    z[0] = -(at[0] - eye[0]); z[1] = -(at[1] - eye[1]); z[2] = -(at[2] - eye[2]);
    u[0] = up[0]; u[1] = up[1]; u[2] = up[2];
    flvecNormalize(z); flvecNormalize(u);
    flvecOuterProduct(x, u, z); flvecNormalize(x);
    flvecOuterProduct(y, z, x);
    m[0][0] = x[0]; m[1][0] = x[1]; m[2][0] = x[2];
    m[0][1] = y[0]; m[1][1] = y[1]; m[2][1] = y[2];
    m[0][2] = z[0]; m[1][2] = z[1]; m[2][2] = z[2];
    m[0][3] = m[1][3] = m[2][3] = 0.0f;
    m[3][0] = -flvecInnerProduct(eye, x);
    m[3][1] = -flvecInnerProduct(eye, y);
    m[3][2] = -flvecInnerProduct(eye, z);
    m[3][3] = 1.0f;
}
/* GL-style perspective in row-vector form; fov = full vertical angle in radians. */
void flmatMakeProjection(FMATRIX m, float n, float f, float fov, float aspect) {
    float h = fov * 0.5f, cot = cosf(h) / sinf(h);
    flmatInit(m);
    m[0][0] = cot / aspect;
    m[1][1] = cot;
    m[2][2] = -(n + f) / (n - f);
    m[2][3] = -1.0f;
    m[3][2] = -(2.0f * n * f) / (n - f);
    m[3][3] = 0.0f;
}
void flmatMakeClipViewport(int x, int y, int w, int h, float n, float f) {
    float hw = (float)(w / 2), hh = (float)(h / 2), r = state_f(0x30);
    FMATRIX *m = &flPS2VIEWPORT;
    flmatInit(*m);
    (*m)[0][0] = hw; (*m)[1][1] = -hh; (*m)[2][2] = f - n;
    (*m)[3][0] = (float)x + hw; (*m)[3][1] = (float)y + hh; (*m)[3][2] = n; (*m)[3][3] = 1.0f;
    (*m)[2][2] *= 0.5f * -r;
    (*m)[3][0] = flViewportCX; (*m)[3][1] = flViewportCY;
    (*m)[3][2] = 0.5f * r;
}
/* Fills flACRVIEWPORT and m (GS screen space, 2048-centred), the flViewport* globals, then flPS2VIEWPORT. */
void flmatMakeViewport(FMATRIX m, int x, int y, int w, int h, float n, float f) {
    float d = f - n, r = state_f(0x30), lx, ly;
    float hw = (float)(w / 2), hh = (float)(h / 2);
    flmatInit(flACRVIEWPORT);
    flACRVIEWPORT[0][0] = hw; flACRVIEWPORT[1][1] = -hh; flACRVIEWPORT[2][2] = d;
    flACRVIEWPORT[3][0] = (float)x + hw; flACRVIEWPORT[3][1] = (float)y + hh;
    flACRVIEWPORT[3][2] = n; flACRVIEWPORT[3][3] = 1.0f;
    flACRVIEWPORT[0][0] /= PS2_ASPECT;
    if (state_i(0) == 0) { y /= 2; h /= 2; }
    hh = (float)(h / 2);
    flmatInit(m);
    m[0][0] = hw; m[1][1] = -hh; m[2][2] = d;
    m[3][0] = (float)x + hw; m[3][1] = (float)y + hh; m[3][2] = n; m[3][3] = 1.0f;
    m[2][2] *= 0.5f * -r;
    m[3][0] += (float)(0x800 - (flWidth >> 1));
    m[3][1] += (float)(0x800 - (flHeight >> 1));
    m[3][2] = 0.5f * r;
    m[0][0] /= PS2_ASPECT;
    flViewportCX = m[3][0]; flViewportCY = m[3][1];
    flViewportDX = (float)x; flViewportDY = (float)y; flViewportDW = (float)w; flViewportDH = (float)h;
    lx = 2048.0f - flViewportCX; if (lx < 0.0f) lx = -lx;
    ly = 2048.0f - flViewportCY; if (ly < 0.0f) ly = -ly;
    flViewportLX = lx = 2048.0f - lx;
    flViewportLY = ly = 2048.0f - ly;
    flmatMakeClipViewport(0, 0, (int)lx, (int)ly, n, f);
}
/* flPS2CLIPPROJ = proj with x/y widened from the viewport to the guard-band (LX/LY) rectangle. */
void flPS2MakeClipProjection(FMATRIX m) {
    float sx, sy;
    flmatCopy(flPS2CLIPPROJ, m);
    sx = flViewportLX / (0.5f * flViewportDW);
    sy = flViewportLY / (0.5f * flViewportDH);
    flPS2CLIPPROJ[0][0] = 2.0f * flPS2CLIPPROJ[0][0] / sx;
    flPS2CLIPPROJ[1][1] = 2.0f * flPS2CLIPPROJ[1][1] / sy;
    flPS2CLIPPROJ[0][0] /= PS2_ASPECT;
}
void flmatrMakeProjection(int idx, float n, float f, float fov, float aspect) {
    flmatMakeProjection(flMATRIX[idx], n, f, fov, aspect);
    flPS2MakeClipProjection(flMATRIX[idx]);
    flmatMul(flPS2VIEWPROJ, flMATRIX[32], flMATRIX[34]);
    flmatMul(flACRVIEWPROJ, flMATRIX[32], flACRVIEWPORT);
}
void flmatrMakeViewport(int idx, int x, int y, int w, int h, float n, float f) {
    flmatMakeViewport(flMATRIX[idx], x, y, w, h, n, f);
    flPS2MakeClipProjection(flMATRIX[32]);
    flmatMul(flPS2VIEWPROJ, flMATRIX[32], flMATRIX[34]);
    flmatMul(flACRVIEWPROJ, flMATRIX[32], flACRVIEWPORT);
    if (state_i(0) == 0) { y /= 2; h /= 2; }
    flPS2SendRenderState_SCISSOR(x, y, w, h, 0);
}
