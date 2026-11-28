#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", CommonTextureReloadA);

M2C_UNK flMemcpy(M2C_UNK, s32, s32, s32);
M2C_UNK flPS2ConvertAlpha(M2C_UNK, s32, s32);
void PaletteConvertRECtoNATIVE(s32 arg0, M2C_UNK arg1, void *arg2);
void PaletteConvertRECtoNATIVE(s32 arg0, M2C_UNK arg1, void *arg2) {
    s32 *p = (s32 *)arg2;
    s32 temp_a3;

    temp_a3 = p[1];
    flMemcpy(arg1, arg0, p[5] * (temp_a3 * p[2]), temp_a3);
    if (p[5] == 4) {
        flPS2ConvertAlpha(arg1, p[1], p[2]);
    }
}

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_stage_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_player_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_demo_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_ad_demo_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_net_grid);

struct Vp6 { s32 a, b, c, d, e, f; };
void flmatMakeLookAt(f32 *, f32 *, f32 *, f32 *);
void flmatrMakeProjection(f32, f32, f32, f32, s32);
extern struct Vp6 acr_viewport;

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
