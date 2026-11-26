/* HAL shaders (P23), shared by the SDL3 GPU backend. Keep the MSL and GLSL bodies in step.
 * Fragment maths on 0..255 values. PortHalState.rules 1 (GS): FST sprite texels snapped to 1/16 + 0.5 then floor (`snap`),
 * STQ sprites (texel_floor, snap 2) the CPU raster's float steps per pixel with round toward zero (port_hal_rtz.h:
 * rdiv/rmul/rfma from fma error terms, intermediates laundered through the uniform zero against fast-math folding;
 * per-sprite x0/span/u0f/du and y0/span/v0f/dv in the flat sx/sy attributes), then trunc;
 * colour truncated like the GS interpolator (cbias 0.01 keeps exact bytes); rules 0 (native front end, host_draw.c):
 * texel floor(uv * size), colour also truncated. Fog after the texture function as the GS raster's
 * (F * C >> 8) + ((255 - F) * FOGCOL >> 8) (F = 255 still drops C by one level), then
 * MODULATE = min(255, t * c >> 7) etc.; output alpha a / 128 (see host_gpu_sdl3.c).
 * linear = 2 replays GS draws with four point samples and GS-style channel rounding;
 * linear = 1 keeps the native front end's hardware linear filter. */
#ifndef PORT_HAL_SHADERS_H
#define PORT_HAL_SHADERS_H

static const char port_hal_msl[] =
"#include <metal_stdlib>\n"
"using namespace metal;\n"
"struct VIn { float3 pos [[attribute(0)]]; float3 uvq [[attribute(1)]]; float4 col [[attribute(2)]]; float4 fog [[attribute(3)]];\n"
"  float4 sx [[attribute(4)]]; float4 sy [[attribute(5)]]; };\n"
"struct VOut { float4 pos [[position]]; float3 uvq; float4 col; float fog; float4 sx [[flat]]; float4 sy [[flat]]; };\n"
"struct VU { float inv_w, inv_h, p0, p1; };\n"
"struct FU { int has_tex, tfx, tcc, atst, aref, afail, persp, snap; float tex_w, tex_h, linear, cbias; float4 fogc; int zero; float inv_scale, p2, p3; };\n"
"float rl(float x, uint z) { return as_type<float>(as_type<uint>(x) ^ z); }\n"
"float rstep(float x, int d) { return as_type<float>(uint(int(as_type<uint>(x)) + d)); }\n"
"float rmul(float a, float b, uint z) { float p = rl(a * b, z); if (p == 0.0) return p; float e = fma(a, b, -p);\n"
"  return (e != 0.0 && (e < 0.0) != (p < 0.0)) ? rstep(p, -1) : p; }\n"
"float rdiv(float a, float b, uint z) { if (a == 0.0) return 0.0; float A = abs(a), B = abs(b), q = rl(precise::divide(A, B), z);\n"
"  for (int k = 0; k < 4 && q > 0.0 && fma(-q, B, A) < 0.0; k++) q = rl(rstep(q, -1), z);\n"
"  for (int k = 0; k < 4; k++) { float n = rl(rstep(q, 1), z); if (fma(-n, B, A) < 0.0) break; q = n; }\n"
"  return (a < 0.0) != (b < 0.0) ? -q : q; }\n"
"float rsum(float a, float b, thread float &e, uint z) { float s = rl(a + b, z), bb = rl(s - a, z), ab = rl(s - bb, z);\n"
"  e = rl(a - ab, z) + rl(b - bb, z); return s; }\n"
"float rfma(float d, float t, float c, uint z) { float p = rl(d * t, z), ep = fma(d, t, -p), es, et, e2;\n"
"  float s = rsum(p, c, es, z), t2 = rsum(es, ep, et, z), s2 = rsum(s, t2, e2, z); if (s2 == 0.0) return 0.0;\n"
"  float r = e2 != 0.0 ? e2 : et; return (r != 0.0 && (r < 0.0) != (s2 < 0.0)) ? rstep(s2, -1) : s2; }\n"
"float rcoord(float i, float4 s, float size, uint z) { return rmul(rdiv(rfma(s.w, rdiv(i + 0.5, s.y, z), s.z, z), size, z), size, z); }\n"
"vertex VOut hal_vs(VIn v [[stage_in]], constant VU &u [[buffer(0)]]) {\n"
"  VOut o; o.pos = float4(v.pos.x * 2.0 * u.inv_w - 1.0, 1.0 - v.pos.y * 2.0 * u.inv_h, v.pos.z, 1.0);\n"
"  o.uvq = v.uvq; o.col = v.col; o.fog = v.fog.x; o.sx = v.sx; o.sy = v.sy; return o; }\n"
"fragment float4 hal_fs(VOut i [[stage_in]], constant FU &u [[buffer(0)]], texture2d<float> tx [[texture(0)]], sampler sm [[sampler(0)]]) {\n"
"  float4 c = floor(i.col * 255.0 + u.cbias);\n"
"  float4 o = c;\n"
"  if (u.has_tex != 0) {\n"
"    float2 uv = u.persp != 0 ? i.uvq.xy / i.uvq.z : i.uvq.xy;\n"
"    float2 sz = float2(u.tex_w, u.tex_h);\n"
"    float2 ts = uv * sz;\n"
"    if (u.snap == 2) { float2 px = floor(i.pos.xy * u.inv_scale); uint z = uint(u.zero);\n"
"      ts = float2(rcoord(px.x - i.sx.x, i.sx, u.tex_w, z), rcoord(px.y - i.sy.x, i.sy, u.tex_h, z)); }\n"
"    float2 tc = u.snap == 1 ? floor(floor(ts * 16.0 + 0.5) / 16.0) : u.snap == 2 ? trunc(ts) : floor(ts);\n"
"    float4 t;\n"
"    if (u.linear > 1.5) {\n"
"      float2 p = ts - 0.5, ij = floor(p), f = p - ij;\n"
"      float4 a = tx.sample(sm, (ij + float2(0.5,0.5)) / sz) * 255.0;\n"
"      float4 b = tx.sample(sm, (ij + float2(1.5,0.5)) / sz) * 255.0;\n"
"      float4 c0 = tx.sample(sm, (ij + float2(0.5,1.5)) / sz) * 255.0;\n"
"      float4 d = tx.sample(sm, (ij + float2(1.5,1.5)) / sz) * 255.0;\n"
"      t = floor(mix(mix(a,b,f.x),mix(c0,d,f.x),f.y) + 0.5);\n"
"    } else t = floor(tx.sample(sm, u.linear != 0.0 ? uv : (tc + 0.5) / sz) * 255.0 + 0.5);\n"
"    if (u.tfx == 0) { o.rgb = min(floor(t.rgb * c.rgb / 128.0), 255.0); o.a = u.tcc != 0 ? min(floor(t.a * c.a / 128.0), 255.0) : c.a; }\n"
"    else if (u.tfx == 1) { o.rgb = t.rgb; o.a = u.tcc != 0 ? t.a : c.a; }\n"
"    else { o.rgb = min(floor(t.rgb * c.rgb / 128.0) + c.a, 255.0); o.a = u.tcc != 0 ? (u.tfx == 2 ? min(t.a + c.a, 255.0) : t.a) : c.a; }\n"
"  }\n"
"  if (u.fogc.w != 0.0) { float f = floor(i.fog * 255.0 + 0.5); o.rgb = floor(f * o.rgb / 256.0) + floor((255.0 - f) * u.fogc.rgb / 256.0); }\n"
"  float a = o.a, r = float(u.aref); bool pass = true;\n"
"  switch (u.atst) { case 0: pass = false; break; case 2: pass = a < r; break; case 3: pass = a <= r; break;\n"
"    case 4: pass = a == r; break; case 5: pass = a >= r; break; case 6: pass = a > r; break; case 7: pass = a != r; break; default: break; }\n"
"  if (!pass && (u.afail == 0 || u.afail == 2)) discard_fragment();\n"
"  return float4(o.rgb / 255.0, min(o.a / 128.0, 1.0)); }\n";

/* GLSL 450 for Vulkan (SDL3 GPU: vertex uniforms set 1, fragment samplers set 2, fragment uniforms set 3). */
static const char port_hal_glsl_vs[] =
"#version 450\n"
"layout(location=0) in vec3 pos; layout(location=1) in vec3 uvq; layout(location=2) in vec4 col; layout(location=3) in vec4 fog;\n"
"layout(location=4) in vec4 sx; layout(location=5) in vec4 sy;\n"
"layout(location=0) out vec3 o_uvq; layout(location=1) out vec4 o_col; layout(location=2) out float o_fog;\n"
"layout(location=3) flat out vec4 o_sx; layout(location=4) flat out vec4 o_sy;\n"
"layout(set=1, binding=0) uniform VU { float inv_w, inv_h, p0, p1; };\n"
"void main() { gl_Position = vec4(pos.x * 2.0 * inv_w - 1.0, 1.0 - pos.y * 2.0 * inv_h, pos.z, 1.0); o_uvq = uvq; o_col = col; o_fog = fog.x; o_sx = sx; o_sy = sy; }\n";
static const char port_hal_glsl_fs[] =
"#version 450\n"
"layout(location=0) in vec3 i_uvq; layout(location=1) in vec4 i_col; layout(location=2) in float i_fog; layout(location=0) out vec4 frag;\n"
"layout(location=3) flat in vec4 i_sx; layout(location=4) flat in vec4 i_sy;\n"
"layout(set=2, binding=0) uniform sampler2D tx;\n"
"layout(set=3, binding=0) uniform FU { int has_tex, tfx, tcc, atst, aref, afail, persp, snap; float tex_w, tex_h, linear, cbias; vec4 fogc; int zero; float inv_scale, p2, p3; };\n"
"float rl(float x, uint z) { return uintBitsToFloat(floatBitsToUint(x) ^ z); }\n"
"float rstep(float x, int d) { return uintBitsToFloat(uint(int(floatBitsToUint(x)) + d)); }\n"
"float rmul(float a, float b, uint z) { float p = rl(a * b, z); if (p == 0.0) return p; float e = fma(a, b, -p);\n"
"  return (e != 0.0 && (e < 0.0) != (p < 0.0)) ? rstep(p, -1) : p; }\n"
"float rdiv(float a, float b, uint z) { if (a == 0.0) return 0.0; float A = abs(a), B = abs(b), q = rl(A / B, z);\n"
"  for (int k = 0; k < 4 && q > 0.0 && fma(-q, B, A) < 0.0; k++) q = rl(rstep(q, -1), z);\n"
"  for (int k = 0; k < 4; k++) { float n = rl(rstep(q, 1), z); if (fma(-n, B, A) < 0.0) break; q = n; }\n"
"  return (a < 0.0) != (b < 0.0) ? -q : q; }\n"
"float rsum(float a, float b, out float e, uint z) { float s = rl(a + b, z), bb = rl(s - a, z), ab = rl(s - bb, z);\n"
"  e = rl(a - ab, z) + rl(b - bb, z); return s; }\n"
"float rfma(float d, float t, float c, uint z) { float p = rl(d * t, z), ep = fma(d, t, -p), es, et, e2;\n"
"  float s = rsum(p, c, es, z), t2 = rsum(es, ep, et, z), s2 = rsum(s, t2, e2, z); if (s2 == 0.0) return 0.0;\n"
"  float r = e2 != 0.0 ? e2 : et; return (r != 0.0 && (r < 0.0) != (s2 < 0.0)) ? rstep(s2, -1) : s2; }\n"
"float rcoord(float i, vec4 s, float size, uint z) { return rmul(rdiv(rfma(s.w, rdiv(i + 0.5, s.y, z), s.z, z), size, z), size, z); }\n"
"void main() {\n"
"  vec4 c = floor(i_col * 255.0 + cbias); vec4 o = c;\n"
"  if (has_tex != 0) {\n"
"    vec2 uv = persp != 0 ? i_uvq.xy / i_uvq.z : i_uvq.xy; vec2 sz = vec2(tex_w, tex_h);\n"
"    vec2 ts = uv * sz;\n"
"    if (snap == 2) { vec2 px = floor(gl_FragCoord.xy * inv_scale); uint z = uint(zero);\n"
"      ts = vec2(rcoord(px.x - i_sx.x, i_sx, tex_w, z), rcoord(px.y - i_sy.x, i_sy, tex_h, z)); }\n"
"    vec2 tc = snap == 1 ? floor(floor(ts * 16.0 + 0.5) / 16.0) : snap == 2 ? trunc(ts) : floor(ts);\n"
"    vec4 t;\n"
"    if (linear > 1.5) {\n"
"      vec2 p = ts - 0.5, ij = floor(p), f = p - ij;\n"
"      vec4 a = texture(tx, (ij + vec2(0.5,0.5)) / sz) * 255.0;\n"
"      vec4 b = texture(tx, (ij + vec2(1.5,0.5)) / sz) * 255.0;\n"
"      vec4 c0 = texture(tx, (ij + vec2(0.5,1.5)) / sz) * 255.0;\n"
"      vec4 d = texture(tx, (ij + vec2(1.5,1.5)) / sz) * 255.0;\n"
"      t = floor(mix(mix(a,b,f.x),mix(c0,d,f.x),f.y) + 0.5);\n"
"    } else t = floor(texture(tx, linear != 0.0 ? uv : (tc + 0.5) / sz) * 255.0 + 0.5);\n"
"    if (tfx == 0) { o.rgb = min(floor(t.rgb * c.rgb / 128.0), 255.0); o.a = tcc != 0 ? min(floor(t.a * c.a / 128.0), 255.0) : c.a; }\n"
"    else if (tfx == 1) { o.rgb = t.rgb; o.a = tcc != 0 ? t.a : c.a; }\n"
"    else { o.rgb = min(floor(t.rgb * c.rgb / 128.0) + c.a, 255.0); o.a = tcc != 0 ? (tfx == 2 ? min(t.a + c.a, 255.0) : t.a) : c.a; }\n"
"  }\n"
"  if (fogc.w != 0.0) { float f = floor(i_fog * 255.0 + 0.5); o.rgb = floor(f * o.rgb / 256.0) + floor((255.0 - f) * fogc.rgb / 256.0); }\n"
"  float a = o.a, r = float(aref); bool pass = true;\n"
"  if (atst == 0) pass = false; else if (atst == 2) pass = a < r; else if (atst == 3) pass = a <= r;\n"
"  else if (atst == 4) pass = a == r; else if (atst == 5) pass = a >= r; else if (atst == 6) pass = a > r; else if (atst == 7) pass = a != r;\n"
"  if (!pass && (afail == 0 || afail == 2)) discard;\n"
"  frag = vec4(o.rgb / 255.0, min(o.a / 128.0, 1.0)); }\n";

#ifdef PORT_HAL_HAVE_SPIRV
#include "port_hal_spirv.h"   /* generated: port_hal_vs_spv[], port_hal_fs_spv[] */
#endif

#endif
