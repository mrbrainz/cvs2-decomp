/* EABI32 <-> o32 bridge for PSP GE/GU 3D Hardware-T&L calls (P20).
 *
 * Complements psp_gu_shim.h and psp_gu_2d_eabi.h without modifying them.
 * Compiled as EABI32 (psp-gcc) in psp_gu_3d_eabi.c; called from clang o32.
 * All >4-arg and float-arg calls route through single-pointer arg structs ($a0).
 */
#ifndef PSP_GU_3D_EABI_H
#define PSP_GU_3D_EABI_H

#ifdef __cplusplus
extern "C" {
#endif

/* PSPSDK <pspgu.h> 3D constants for o32 callers */
#ifndef GU_TRIANGLE_STRIP
#define GU_TRIANGLE_STRIP 4
#define GU_TRIANGLE_FAN   5
#endif

#ifndef GU_PROJECTION
#define GU_PROJECTION 0
#define GU_VIEW       1
#define GU_MODEL      2
#define GU_TEXTURE    3
#endif

#ifndef GU_NORMAL_32BITF
#define GU_NORMAL_32BITF (3 << 5)
#endif

#ifndef GU_INDEX_16BIT
#define GU_INDEX_16BIT (2 << 11)
#endif

#ifndef GU_TRANSFORM_3D
#define GU_TRANSFORM_3D (0 << 23)
#endif

#ifndef GU_LIGHTING
#define GU_LIGHTING 10
#define GU_LIGHT0   11
#define GU_LIGHT1   12
#define GU_LIGHT2   13
#define GU_LIGHT3   14
#endif

#ifndef GU_TEXTURE_COORDS
#define GU_TEXTURE_COORDS  0
#define GU_TEXTURE_MATRIX  1
#define GU_ENVIRONMENT_MAP 2
#endif

#ifndef GU_POSITION
#define GU_POSITION          0
#define GU_UV                1
#define GU_NORMALIZED_NORMAL 2
#endif

#ifndef GU_AMBIENT
#define GU_AMBIENT              1
#define GU_DIFFUSE              2
#define GU_SPECULAR             4
#define GU_AMBIENT_AND_DIFFUSE  (GU_AMBIENT | GU_DIFFUSE)
#define GU_DIFFUSE_AND_SPECULAR (GU_DIFFUSE | GU_SPECULAR)
#endif

#ifndef GU_SINGLE_COLOR
#define GU_SINGLE_COLOR            0
#define GU_SEPARATE_SPECULAR_COLOR 1
#endif

#ifndef GU_DIRECTIONAL
#define GU_DIRECTIONAL 0
#define GU_POINTLIGHT  1
#define GU_SPOTLIGHT   2
#endif

/* Single-pointer arg structs for >4-arg and float-arg 3D sceGu* calls */
typedef struct { int type; const float *matrix; } GuSetMatrixArgs;
typedef struct { int light, type, components; float x, y, z; } GuLightArgs;
typedef struct { int light, component; unsigned int color; } GuLightColorArgs;
typedef struct { int light; float atten0, atten1, atten2; } GuLightAttArgs;
typedef struct { int mode; } GuLightModeArgs;
typedef struct { unsigned int color; } GuAmbientArgs;
typedef struct { int mode, color; } GuMaterialArgs;
typedef struct { float power; } GuSpecularArgs;
typedef struct { float near_z, far_z; unsigned int color; } GuFogArgs;
typedef struct { int mode; unsigned int lu, lv; } GuTexMapModeArgs;
typedef struct { int mode; } GuTexProjMapModeArgs;
typedef struct { unsigned int color; } GuTexEnvColorArgs;
typedef struct { int components; } GuColorMaterialArgs;
typedef struct { float u, v; } GuTexUVArgs;

void gu_set_matrix(const GuSetMatrixArgs *a);
void gu_light(const GuLightArgs *a);
void gu_light_color(const GuLightColorArgs *a);
void gu_light_att(const GuLightAttArgs *a);
void gu_light_mode(const GuLightModeArgs *a);
void gu_ambient(const GuAmbientArgs *a);
void gu_material(const GuMaterialArgs *a);
void gu_specular(const GuSpecularArgs *a);
void gu_fog(const GuFogArgs *a);
void gu_tex_map_mode(const GuTexMapModeArgs *a);
void gu_tex_proj_map_mode(const GuTexProjMapModeArgs *a);
void gu_tex_env_color(const GuTexEnvColorArgs *a);
void gu_color_material(const GuColorMaterialArgs *a);
void gu_tex_offset(const GuTexUVArgs *a);
void gu_tex_scale(const GuTexUVArgs *a);

/* <=4 integer/pointer arg convenience wrappers */
void psp_gu_set_matrix(int type, const float *matrix);
void psp_gu_light_color(int light, int component, unsigned int color);
void psp_gu_light_mode(int mode);
void psp_gu_ambient(unsigned int color);
void psp_gu_material(int mode, int color);
void psp_gu_tex_map_mode(int mode, unsigned int lu, unsigned int lv);
void psp_gu_tex_proj_map_mode(int mode);
void psp_gu_tex_env_color(unsigned int color);
void psp_gu_color_material(int components);
void psp_gu_emissive(unsigned int color); /* material emissive RGB */

#ifdef __cplusplus
}
#endif

#endif /* PSP_GU_3D_EABI_H */
