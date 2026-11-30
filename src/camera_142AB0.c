#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK flMemcpy();
void PaletteConvertRECtoNATIVE(s32 arg0, M2C_UNK arg1, void *arg2);
M2C_UNK flLockTexture(M2C_UNK, s32, M2C_UNK *, M2C_UNK);
M2C_UNK flLockPalette(s32, u32, void *, s32);
M2C_UNK flReloadTexture(s32, s32 *);
M2C_UNK flUnlockPalette(u32);
M2C_UNK flUnlockTexture(s32);
extern u8 TexCtrlWork[];
extern u8 TexWork[];
void CommonTextureReloadA(s32 arg0, s32 arg1, s32 arg2);
void CommonTextureReloadA(s32 arg0, s32 arg1, s32 arg2) {
    struct { s32 w[0x14]; } tex;
    struct { s32 w[0x13]; } pal;
    s32 id;
    s32 m = 0xFFFF;

    id = ((s32 *)TexWork)[*(s8 *)(arg0 + TexCtrlWork)];
    if (id != -1) {
        flLockTexture(0, id & m, (M2C_UNK *)&tex, 3);
        flMemcpy(tex.w[4], arg1, tex.w[3] * tex.w[2]);
        flUnlockTexture(id & m);
        if (arg2 != 0) {
            if (tex.w[5] == 0 || tex.w[5] == 1) {
                flLockPalette(0, (u32)(id & 0xFFFF0000) >> 0x10, &pal, 3);
                PaletteConvertRECtoNATIVE(arg2, pal.w[4], &pal);
                flUnlockPalette((u32)(id & 0xFFFF0000) >> 0x10);
            }
        }
        flReloadTexture(1, &id);
    }
}

M2C_UNK flPS2ConvertAlpha(M2C_UNK, s32, s32);
void PaletteConvertRECtoNATIVE(s32 arg0, M2C_UNK arg1, void *arg2) {
    s32 *p = (s32 *)arg2;
    s32 temp_a3;

    temp_a3 = p[1];
    flMemcpy(arg1, arg0, p[5] * (temp_a3 * p[2]), temp_a3);
    if (p[5] == 4) {
        flPS2ConvertAlpha(arg1, p[1], p[2]);
    }
}

struct Vp6 { s32 a, b, c, d, e, f; };
void flmatMakeLookAt(f32 *, f32 *, f32 *, f32 *);
void flmatrMakeProjection(f32, f32, f32, f32, s32);
extern struct Vp6 acr_viewport;

typedef struct { f32 x, y, z; } CgV3;
typedef struct { CgV3 eye; CgV3 tgt; f32 pad18[6]; f32 fov; s32 u34; u16 u38; s16 u3A; s16 u3C; s16 u3E; } CgCam;
extern CgCam cam_w[];
extern s8 stage_type;
extern f32 stage_angle_tbl__38[][2];
f32 flSqrt(f32);
f32 flTan(f32);
f32 flSin(f32);
f32 flCos(f32);
void camera_set_on_stage_grid(s32 arg0);
void camera_set_on_stage_grid(s32 arg0) {
    f32 mtx[16];
    struct Vp6 vp;
    f32 eye[4];
    f32 tgt[4];
    f32 up[4];
    CgCam *c;
    f32 d;
    f32 a;
    f32 b;
    f32 dx;
    f32 dz;

    c = &cam_w[arg0];
    eye[0] = c->eye.x;
    eye[1] = c->eye.y;
    eye[2] = c->eye.z;
    tgt[0] = c->tgt.x;
    tgt[1] = c->tgt.y;
    tgt[2] = c->tgt.z;
    if (arg0 == 0) {
        dx = tgt[0] - eye[0];
        dz = tgt[2] - eye[2];
        d = flSqrt(dx * dx + dz * dz);
        tgt[1] += d * flTan(3.1415927f * stage_angle_tbl__38[stage_type][0] / 180.0f);
        eye[1] += d * flTan(3.1415927f * (b = stage_angle_tbl__38[stage_type][1]) / 180.0f);
    }
    up[0] = flSin(6.2831855f * (f32)(c->u38 & 0xFFFF) / 65536.0f);
    up[1] = flCos(6.2831855f * (f32)(c->u38 & 0xFFFF) / 65536.0f);
    up[2] = 0.0f;
    vp = acr_viewport;
    a = c->fov;
    flmatrMakeProjection(120000.0f, 1.0f, 3.1415927f * a / 180.0f, 1.0f, 0x20);
    flSetRenderState(0x18, (s32)&vp);
    flmatMakeLookAt(mtx, eye, tgt, up);
    flSetRenderState(0x16, (s32)mtx);
}

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_player_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_demo_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_ad_demo_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_net_grid);

void camera_set_on_gauge_grid(void);
void camera_set_on_gauge_grid(void) {
    f32 view[16];
    f32 l0;
    f32 l1;
    f32 l2;
    f32 l3;
    struct Vp6 vp;
    f32 eye[4];
    f32 at[4];
    f32 up[4];

    at[0] = 0.0f;
    at[1] = 0.0f;
    at[2] = -1.0f;
    up[0] = 0.0f;
    up[1] = 1.0f;
    eye[0] = 0.0f;
    eye[1] = 0.0f;
    eye[2] = 0.0f;
    up[2] = 0.0f;
    vp = acr_viewport;
    vp.d = 0x1E0;
    vp.b -= 16.0f;
    l2 = 1.2870018f;
    l3 = 1.0f;
    l0 = 3000.0f;
    l1 = 1.0f;
    flmatrMakeProjection(l0, l1, l2, l3, 0x20);
    flSetRenderState(0x18, (s32)&vp);
    flmatMakeLookAt(view, eye, at, up);
    flSetRenderState(0x16, (s32)view);
}


void camera_set_on_cockpit_grid(void);
void camera_set_on_cockpit_grid(void) {
    f32 view[16];
    f32 l2;
    f32 l3;
    f32 l0;
    f32 l1;
    struct Vp6 vp;
    f32 eye[4];
    f32 at[4];
    f32 up[4];

    at[0] = 0.0f;
    at[1] = 0.0f;
    at[2] = -1.0f;
    up[0] = 0.0f;
    up[1] = 1.0f;
    eye[0] = 0.0f;
    eye[1] = 0.0f;
    eye[2] = 0.0f;
    up[2] = 0.0f;
    vp = acr_viewport;
    vp.d = 0x1E0;
    vp.b -= 16.0f;
    l2 = 1.2870018f;
    l3 = 1.0f;
    l0 = 12000.0f;
    l1 = 0.1f;
    flmatrMakeProjection(l0, l1, l2, l3, 0x20);
    flSetRenderState(0x18, (s32)&vp);
    flmatMakeLookAt(view, eye, at, up);
    flSetRenderState(0x16, (s32)view);
}


void camera_set_on_cockpit2_grid(void);
void camera_set_on_cockpit2_grid(void) {
    f32 view[16];
    f32 l2;
    f32 l3;
    f32 l0;
    f32 l1;
    struct Vp6 vpv;
    f32 eye[4];
    f32 at[4];
    f32 up[4];

    at[0] = 0.0f;
    at[1] = 0.0f;
    at[2] = -1.0f;
    up[0] = 0.0f;
    up[1] = 1.0f;
    eye[0] = 0.0f;
    eye[1] = 0.0f;
    eye[2] = 0.0f;
    up[2] = 0.0f;
    vpv = acr_viewport;
    vpv.d = 0x1E0;
    vpv.b -= 16.0f;
    l2 = 1.2870018f;
    l3 = 1.0f;
    l0 = 12000.0f;
    l1 = 1.0f;
    flmatrMakeProjection(l0, l1, l2, l3, 0x20);
    flSetRenderState(0x18, (s32)&vpv);
    flmatMakeLookAt(view, eye, at, up);
    flSetRenderState(0x16, (s32)view);
}
