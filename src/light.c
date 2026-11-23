#include "common.h"
#include "plw.h"

typedef struct { f32 x, y, z, w; } LV4;
typedef struct { f32 x, y, z; } LV3;
typedef struct { s32 f0; LV4 dfs; LV4 spc; LV4 amb; LV3 dir; LV3 pos; } ACRL;
extern ACRL acr_light;
extern LV4 default_light_amb;
extern LV4 default_light_dfs;
extern LV3 default_light_dir;
extern LV3 default_light_pos;
extern LV4 default_light_spc;
void light_set(s32 arg0);
void light_set(s32 arg0) {
    s32 v;
    s32 w;
    switch (arg0) {
    case 0:
    case 2:
    case 5:
        v = arg0 * 4;
        acr_light.dfs.w = (&default_light_dfs.x)[v];
        acr_light.dfs.x = (&default_light_dfs.y)[v];
        acr_light.dfs.y = (&default_light_dfs.z)[v];
        acr_light.dfs.z = (&default_light_dfs.w)[v];
        acr_light.amb.w = (&default_light_amb.x)[v];
        acr_light.amb.x = (&default_light_amb.y)[v];
        acr_light.amb.y = (&default_light_amb.z)[v];
        acr_light.amb.z = (&default_light_amb.w)[v];
        w = arg0 * 3;
        {
        LV3 *d = (LV3 *)(&default_light_dir.x + w);
        acr_light.pos = *d;
        }
        acr_light.dir.x = -(&default_light_dir.x)[w];
        acr_light.dir.y = -(&default_light_dir.y)[w];
        acr_light.dir.z = -(&default_light_dir.z)[w];
        flSetRenderState(0x59, (s32)&acr_light);
        flSetRenderState(0x5A, (s32)&acr_light);
        flSetRenderState(0x5B, (s32)&acr_light);
        break;
    case 1:
    case 3:
    case 4: {
        s32 sp20[24];
        v = arg0 * 4;
        acr_light.dfs.w = (&default_light_dfs.x)[v];
        acr_light.dfs.x = (&default_light_dfs.y)[v];
        acr_light.dfs.y = (&default_light_dfs.z)[v];
        acr_light.dfs.z = (&default_light_dfs.w)[v];
        acr_light.amb.w = (&default_light_amb.x)[v];
        acr_light.amb.x = (&default_light_amb.y)[v];
        acr_light.amb.y = (&default_light_amb.z)[v];
        acr_light.amb.z = (&default_light_amb.w)[v];
        w = arg0 * 3;
        {
        LV3 *d = (LV3 *)(&default_light_dir.x + w);
        acr_light.pos = *d;
        }
        acr_light.dir.x = -(&default_light_dir.x)[w];
        acr_light.dir.y = -(&default_light_dir.y)[w];
        acr_light.dir.z = -(&default_light_dir.z)[w];
        sp20[1] = 0; sp20[2] = 0; sp20[3] = 0; sp20[4] = 0;
        sp20[9] = 0; sp20[10] = 0; sp20[11] = 0; sp20[12] = 0; sp20[13] = 0; sp20[14] = 0; sp20[15] = 0;
        flSetRenderState(0x59, (s32)&acr_light);
        flSetRenderState(0x5A, (s32)sp20);
        flSetRenderState(0x5B, (s32)sp20);
        break;
    }
    }
}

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
