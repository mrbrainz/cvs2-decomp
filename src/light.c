#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/light", light_set);

typedef struct { f32 x, y, z, w; } LV4;
typedef struct { f32 x, y, z; } LV3;
typedef struct { s32 f0; LV4 dfs; LV4 spc; LV4 amb; LV3 dir; LV3 pos; } ACRL;
extern ACRL acr_light;
extern LV4 default_light_amb;
extern LV4 default_light_dfs;
extern LV3 default_light_dir;
extern LV3 default_light_pos;
extern LV4 default_light_spc;
void AR_light_init(void);
void AR_light_init(void) {
    acr_light.f0 = 0;
    acr_light.dfs = default_light_dfs;
    acr_light.spc = default_light_spc;
    acr_light.amb = default_light_amb;
    acr_light.dir = default_light_dir;
    acr_light.pos = default_light_pos;
    flSetRenderState(0x59, (s32)&acr_light);
    flSetRenderState(0x5A, (s32)&acr_light);
    flSetRenderState(0x5B, (s32)&acr_light);
    flSetRenderState(1, 0);
    flSetRenderState(2, 0);
}
