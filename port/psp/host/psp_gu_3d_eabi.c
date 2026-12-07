/* psp-gcc (EABI32): 3D sceGu* wrappers for clang o32 callers (P20). */
#include <pspgu.h>
#include "psp_gu_3d_eabi.h"

void gu_set_matrix(const GuSetMatrixArgs *a)
{
    sceGuSetMatrix(a->type, (const ScePspFMatrix4 *)a->matrix);
}

void gu_light(const GuLightArgs *a)
{
    ScePspFVector3 pos = { a->x, a->y, a->z };
    sceGuLight(a->light, a->type, a->components, &pos);
}

void gu_light_color(const GuLightColorArgs *a)
{
    sceGuLightColor(a->light, a->component, a->color);
}

void gu_light_att(const GuLightAttArgs *a)
{
    sceGuLightAtt(a->light, a->atten0, a->atten1, a->atten2);
}

void gu_light_mode(const GuLightModeArgs *a)
{
    sceGuLightMode(a->mode);
}

void gu_ambient(const GuAmbientArgs *a)
{
    sceGuAmbient(a->color);
}

void gu_material(const GuMaterialArgs *a)
{
    sceGuMaterial(a->mode, a->color);
}

void gu_specular(const GuSpecularArgs *a)
{
    sceGuSpecular(a->power);
}

void gu_fog(const GuFogArgs *a)
{
    sceGuFog(a->near_z, a->far_z, a->color);
}

void gu_tex_map_mode(const GuTexMapModeArgs *a)
{
    sceGuTexMapMode(a->mode, a->lu, a->lv);
}

void gu_tex_proj_map_mode(const GuTexProjMapModeArgs *a)
{
    sceGuTexProjMapMode(a->mode);
}

void gu_tex_env_color(const GuTexEnvColorArgs *a)
{
    sceGuTexEnvColor(a->color);
}

void gu_color_material(const GuColorMaterialArgs *a)
{
    sceGuColorMaterial(a->components);
}

void gu_tex_offset(const GuTexUVArgs *a)
{
    sceGuTexOffset(a->u, a->v);
}

void gu_tex_scale(const GuTexUVArgs *a)
{
    sceGuTexScale(a->u, a->v);
}

void psp_gu_set_matrix(int type, const float *matrix)
{
    sceGuSetMatrix(type, (const ScePspFMatrix4 *)matrix);
}

void psp_gu_light_color(int light, int component, unsigned int color)
{
    sceGuLightColor(light, component, color);
}

void psp_gu_light_mode(int mode)
{
    sceGuLightMode(mode);
}

void psp_gu_ambient(unsigned int color)
{
    sceGuAmbient(color);
}

void psp_gu_material(int mode, int color)
{
    sceGuMaterial(mode, color);
}

void psp_gu_tex_map_mode(int mode, unsigned int lu, unsigned int lv)
{
    sceGuTexMapMode(mode, lu, lv);
}

void psp_gu_tex_proj_map_mode(int mode)
{
    sceGuTexProjMapMode(mode);
}

void psp_gu_tex_env_color(unsigned int color)
{
    sceGuTexEnvColor(color);
}

void psp_gu_color_material(int components)
{
    sceGuColorMaterial(components);
}

void psp_gu_emissive(unsigned int color)
{
    sceGuSendCommandi(84, (int)(color & 0xFFFFFFu));
}
