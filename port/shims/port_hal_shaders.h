/* HAL shaders (P23), shared by the SDL3 GPU backend. Keep the MSL and GLSL bodies in step.
 * Fragment maths on 0..255 values. PortHalState.rules 1 (GS): FST sprite texels snapped to 1/16 + 0.5 then floor (`snap`),
 * STQ sprites (texel_floor, snap 2) the CPU raster's float steps per pixel with round toward zero (port_hal_rtz.h:
 * rdiv/rmul/rfma from fma error terms, intermediates laundered through the uniform zero against fast-math folding;
 * per-sprite x0/span/u0f/du and y0/span/v0f/dv in the flat sx/sy attributes), then trunc;
 * Above 1x (uniform wp1, P143) the RTZ helpers take the plain float operation (fast; exactness only matters at 1x,
 * where every pixel reproduces the CPU raster) while the integer Z (tzint) stays exact, since Z ties decide layers.
 * Both exact modes evaluate at the fragment centre in virtual pixels (pos / render scale): at 1x that is x + 0.5, the
 * raster's own pixel centre; at N x every output pixel takes its own sub-pixel position (P143).
 * GS triangles (snap 3) are drawn as their pixel bounding box and repeat the CPU raster per pixel: barycentric weights
 * from the flat setup in sx/sy (port_rtz_tri_setup), its w >= -1e-4 coverage test, s/t/q (or FST u/v), Gouraud colour,
 * fog and z from the flat values ta = (s0, s1, s2, fog0), tb = t (fog1), tq = q (fog2), c0..c2 = vertex colours and zz,
 * all rounded toward zero; depth written as z2 + (z0 - z2) w0 + (z1 - z2) w1 (a constant Z stays exact for GEQUAL ties);
 * colour truncated like the GS interpolator (cbias 0.01 keeps exact bytes); rules 0 (native front end, host_draw.c):
 * texel floor(uv * size), colour also truncated. Fog after the texture function as the GS raster's
 * (F * C >> 8) + ((255 - F) * FOGCOL >> 8) (F = 255 still drops C by one level), then
 * MODULATE = min(255, t * c >> 7) etc.; output alpha a / 128 (see host_gpu_sdl3.c).
 * linear = 2 replays GS draws with four point samples and GS-style channel rounding (exact RTZ chain of the raster's
 * lerpChannel for snap 2/3);
 * linear = 1 keeps the native front end's hardware linear filter.
 * wp0 > 1 (P141): the texture was upscaled wp0 times at upload (Scale2x); tex_w/tex_h stay the GS size, so the GS
 * texel maths and wrap modes are unchanged and the sub-texel position picks the upscaled texel (nearest). */
#ifndef PORT_HAL_SHADERS_H
#define PORT_HAL_SHADERS_H

static const char port_hal_msl[] =
"#include <metal_stdlib>\n"
"using namespace metal;\n"
"struct VIn { float3 pos [[attribute(0)]]; float3 uvq [[attribute(1)]]; float4 col [[attribute(2)]]; float4 fog [[attribute(3)]];\n"
"  float4 sx [[attribute(4)]]; float4 sy [[attribute(5)]]; float4 ta [[attribute(6)]]; float4 tb [[attribute(7)]];\n"
"  float4 tq [[attribute(8)]]; float4 c0 [[attribute(9)]]; float4 c1 [[attribute(10)]]; float4 c2 [[attribute(11)]]; float4 zz [[attribute(12)]]; };\n"
"struct VOut { float4 pos [[position]]; float3 uvq; float4 col; float fog; float4 sx [[flat]]; float4 sy [[flat]];\n"
"  float4 ta [[flat]]; float4 tb [[flat]]; float4 tq [[flat]]; float4 c0 [[flat]]; float4 c1 [[flat]]; float4 c2 [[flat]]; float4 zz [[flat]]; };\n"
"struct FOut { float4 col [[color(0)]]; float depth [[depth(any)]]; };\n"
"struct VU { float inv_w, inv_h, p0, p1; };\n"
"struct FU { int has_tex, tfx, tcc, atst, aref, afail, persp, snap; float tex_w, tex_h, linear, cbias; float4 fogc; int zero; float inv_scale, p2, inv_scale_y;\n"
"  int wu, wv, umin, umax, vmin, vmax, wp0, wp1; };\n"
"float wrapc(float c, float size, int mode, int mn, int mx) { int i = int(c);\n"
"  if (mode == 0) return float(uint(i) & uint(size - 1.0)); if (mode == 1) return float(clamp(i, 0, int(size) - 1));\n"
"  if (mode == 2) return float(min(max(i, mn), mx)); if (mode == 3) return float((uint(i) & uint(mn)) | uint(mx)); return c; }\n"
"float2 wrap2(float2 c, float2 sz, constant FU &u) { return float2(wrapc(c.x, sz.x, u.wu, u.umin, u.umax), wrapc(c.y, sz.y, u.wv, u.vmin, u.vmax)); }\n"
"float rl(float x, uint z) { return as_type<float>(as_type<uint>(x) ^ (z & 0x7FFFFFFFu)); }\n"
"float rstep(float x, int d) { return as_type<float>(uint(int(as_type<uint>(x)) + d)); }\n"
"float rmul(float a, float b, uint z) { if ((z >> 31) != 0u) return a * b; float p = rl(a * b, z); if (p == 0.0) return p; float e = fma(a, b, -p);\n"
"  return (e != 0.0 && (e < 0.0) != (p < 0.0)) ? rstep(p, -1) : p; }\n"
"float rdiv(float a, float b, uint z) { if ((z >> 31) != 0u) return a / b; if (a == 0.0) return 0.0; float A = abs(a), B = abs(b), q = rl(precise::divide(A, B), z);\n"
"  for (int k = 0; k < 4 && q > 0.0 && fma(-q, B, A) < 0.0; k++) q = rl(rstep(q, -1), z);\n"
"  for (int k = 0; k < 4; k++) { float n = rl(rstep(q, 1), z); if (fma(-n, B, A) < 0.0) break; q = n; }\n"
"  return (a < 0.0) != (b < 0.0) ? -q : q; }\n"
"float rsum(float a, float b, thread float &e, uint z) { float s = rl(a + b, z), bb = rl(s - a, z), ab = rl(s - bb, z);\n"
"  e = rl(a - ab, z) + rl(b - bb, z); return s; }\n"
"float rfma(float d, float t, float c, uint z) { if ((z >> 31) != 0u) return fma(d, t, c); float p = rl(d * t, z), ep = fma(d, t, -p), es, et, e2;\n"
"  float s = rsum(p, c, es, z), t2 = rsum(es, ep, et, z), s2 = rsum(s, t2, e2, z); if (s2 == 0.0) return 0.0;\n"
"  float r = e2 != 0.0 ? e2 : et; return (r != 0.0 && (r < 0.0) != (s2 < 0.0)) ? rstep(s2, -1) : s2; }\n"
"float rcoord(float c, float4 s, float size, uint z) { return rmul(rdiv(rfma(s.w, rdiv(c, s.y, z), s.z, z), size, z), size, z); }\n"
"float rsub(float a, float b, uint z) { if ((z >> 31) != 0u) return a - b; float e; float s = rsum(a, -b, e, z); if (s == 0.0) return 0.0;\n"
"  return (e != 0.0 && (e < 0.0) != (s < 0.0)) ? rstep(s, -1) : s; }\n"
"float rlerp(float a0, float a1, float a2, float3 w, uint z) { return rfma(a2, w.z, rfma(a0, w.x, rmul(a1, w.y, z), z), z); }\n"
"float rgour(float a0, float a1, float a2, float3 w, uint z) { return clamp(trunc(rfma(a1 - a2, w.y, rfma(a0 - a2, w.x, a2, z), z)), 0.0, 255.0); }\n"
"float tzint(float3 zz, float3 w, uint z) { float p0 = rl(zz.x * w.x, z), p1 = rl(zz.y * w.y, z), p2 = rl(zz.z * w.z, z), e1, e2;\n"
"  float lo = fma(zz.x, w.x, -p0) + fma(zz.y, w.y, -p1) + fma(zz.z, w.z, -p2); float s = rsum(rsum(p1, p0, e1, z), p2, e2, z);\n"
"  lo += e1 + e2; float n = floor(s); float k = floor(rl(rl(s - n, z) - 0.5, z) + lo) + 1.0; return max(n + k, 0.0); }\n"
"float rbil1(float a, float b, float c, float d, float2 f, uint z) { float top = rfma(b - a, f.x, a, z), bot = rfma(d - c, f.x, c, z);\n"
"  return clamp(floor(rfma(rsub(bot, top, z), f.y, top, z) + 0.5), 0.0, 255.0); }\n"
"vertex VOut hal_vs(VIn v [[stage_in]], constant VU &u [[buffer(0)]]) {\n"
"  VOut o; o.pos = float4(v.pos.x * 2.0 * u.inv_w - 1.0, 1.0 - v.pos.y * 2.0 * u.inv_h, v.pos.z, 1.0);\n"
"  o.uvq = v.uvq; o.col = v.col; o.fog = v.fog.x; o.sx = v.sx; o.sy = v.sy;\n"
"  o.ta = v.ta; o.tb = v.tb; o.tq = v.tq; o.c0 = v.c0; o.c1 = v.c1; o.c2 = v.c2; o.zz = v.zz; return o; }\n"
"fragment FOut hal_fs(VOut i [[stage_in]], constant FU &u [[buffer(0)]], texture2d<float> tx [[texture(0)]], sampler sm [[sampler(0)]]) {\n"
"  float4 c = floor(i.col * 255.0 + u.cbias); float fogv = floor(i.fog * 255.0 + 0.5); float depth = i.pos.z; float3 w = 0.0;\n"
"  if (u.snap == 3) { uint z = uint(u.zero) | (u.wp1 != 0 ? 0x80000000u : 0u); float2 p = i.pos.xy * float2(u.inv_scale, u.inv_scale_y);\n"
"    float dx = rsub(p.x, i.sx.x, z), dy = rsub(p.y, i.sx.y, z);\n"
"    w.x = rmul(i.sy.w, rmul(i.sy.z, rfma(i.sx.z, dx, rmul(i.sx.w, dy, z), z), z), z);\n"
"    w.y = rmul(i.sy.w, rmul(i.sy.z, rfma(i.sy.x, dx, rmul(i.sy.y, dy, z), z), z), z);\n"
"    w.z = rsub(rsub(1.0, w.x, z), w.y, z);\n"
"    if (w.x < -1.0e-4 || w.y < -1.0e-4 || w.z < -1.0e-4) discard_fragment();\n"
"    c = float4(rgour(i.c0.x, i.c1.x, i.c2.x, w, z), rgour(i.c0.y, i.c1.y, i.c2.y, w, z), rgour(i.c0.z, i.c1.z, i.c2.z, w, z), rgour(i.c0.w, i.c1.w, i.c2.w, w, z));\n"
"    fogv = rgour(i.ta.w, i.tb.w, i.tq.w, w, z);\n"
"    depth = clamp(tzint(i.zz.xyz, w, z) * u.p2, 0.0, 1.0); }\n"
"  float4 o = c;\n"
"  if (u.has_tex != 0) {\n"
"    float2 uv = u.persp != 0 ? i.uvq.xy / i.uvq.z : i.uvq.xy;\n"
"    float2 sz = float2(u.tex_w, u.tex_h);\n"
"    float2 ts = uv * sz;\n"
"    if (u.snap == 3) { uint z = uint(u.zero) | (u.wp1 != 0 ? 0x80000000u : 0u);\n"
"      if (u.persp != 0) { float q = rlerp(i.tq.x, i.tq.y, i.tq.z, w, z); q = abs(q) > 1.0e-8 ? q : 1.0; float iq = rdiv(1.0, q, z);\n"
"        ts = float2(rmul(rmul(rlerp(i.ta.x, i.ta.y, i.ta.z, w, z), iq, z), sz.x, z), rmul(rmul(rlerp(i.tb.x, i.tb.y, i.tb.z, w, z), iq, z), sz.y, z)); }\n"
"      else ts = float2(float(uint(int(trunc(rlerp(i.ta.x, i.ta.y, i.ta.z, w, z)))) & 0xFFFFu), float(uint(int(trunc(rlerp(i.tb.x, i.tb.y, i.tb.z, w, z)))) & 0xFFFFu)) / 16.0; }\n"
"    if (u.snap == 2) { float2 px = i.pos.xy * float2(u.inv_scale, u.inv_scale_y); uint z = uint(u.zero) | (u.wp1 != 0 ? 0x80000000u : 0u);\n"
"      ts = float2(rcoord(px.x - i.sx.x, i.sx, u.tex_w, z), rcoord(px.y - i.sy.x, i.sy, u.tex_h, z)); }\n"
"    float2 tc = u.snap == 1 ? floor(floor(ts * 16.0 + 0.5) / 16.0) : u.snap >= 2 ? trunc(ts) : floor(ts);\n"
"    float4 t;\n"
"    if (u.linear > 1.5) {\n"
"      uint z = uint(u.zero) | (u.wp1 != 0 ? 0x80000000u : 0u); float2 p = u.snap >= 2 ? float2(rsub(ts.x, 0.5, z), rsub(ts.y, 0.5, z)) : ts - 0.5, ij = floor(p);\n"
"      float2 f = u.snap >= 2 ? float2(rsub(p.x, ij.x, z), rsub(p.y, ij.y, z)) : p - ij;\n"
"      float4 a = tx.sample(sm, (wrap2(ij, sz, u) + 0.5) / sz) * 255.0;\n"
"      float4 b = tx.sample(sm, (wrap2(ij + float2(1.0,0.0), sz, u) + 0.5) / sz) * 255.0;\n"
"      float4 c0 = tx.sample(sm, (wrap2(ij + float2(0.0,1.0), sz, u) + 0.5) / sz) * 255.0;\n"
"      float4 d = tx.sample(sm, (wrap2(ij + float2(1.0,1.0), sz, u) + 0.5) / sz) * 255.0;\n"
"      t = u.snap >= 2 ? float4(rbil1(a.x, b.x, c0.x, d.x, f, z), rbil1(a.y, b.y, c0.y, d.y, f, z), rbil1(a.z, b.z, c0.z, d.z, f, z), rbil1(a.w, b.w, c0.w, d.w, f, z))\n"
"                      : floor(mix(mix(a,b,f.x),mix(c0,d,f.x),f.y) + 0.5);\n"
"    } else t = floor(tx.sample(sm, u.linear != 0.0 ? uv : (wrap2(tc, sz, u) + (u.wp0 > 1 ? clamp(ts - tc, 0.0, 0.999) : 0.5)) / sz) * 255.0 + 0.5);\n"
"    if (u.tfx == 0) { o.rgb = min(floor(t.rgb * c.rgb / 128.0), 255.0); o.a = u.tcc != 0 ? min(floor(t.a * c.a / 128.0), 255.0) : c.a; }\n"
"    else if (u.tfx == 1) { o.rgb = t.rgb; o.a = u.tcc != 0 ? t.a : c.a; }\n"
"    else { o.rgb = min(floor(t.rgb * c.rgb / 128.0) + c.a, 255.0); o.a = u.tcc != 0 ? (u.tfx == 2 ? min(t.a + c.a, 255.0) : t.a) : c.a; }\n"
"  }\n"
"  if (u.fogc.w != 0.0) { float f = fogv; o.rgb = floor(f * o.rgb / 256.0) + floor((255.0 - f) * u.fogc.rgb / 256.0); }\n"
"  float a = o.a, r = float(u.aref); bool pass = true;\n"
"  switch (u.atst) { case 0: pass = false; break; case 2: pass = a < r; break; case 3: pass = a <= r; break;\n"
"    case 4: pass = a == r; break; case 5: pass = a >= r; break; case 6: pass = a > r; break; case 7: pass = a != r; break; default: break; }\n"
"  if (!pass && (u.afail == 0 || u.afail == 2)) discard_fragment();\n"
"  FOut fo; fo.col = float4(o.rgb / 255.0, min(o.a / 128.0, 1.0)); fo.depth = depth; return fo; }\n";

/* GLSL 450 for Vulkan (SDL3 GPU: vertex uniforms set 1, fragment samplers set 2, fragment uniforms set 3). */
static const char port_hal_glsl_vs[] =
"#version 450\n"
"layout(location=0) in vec3 pos; layout(location=1) in vec3 uvq; layout(location=2) in vec4 col; layout(location=3) in vec4 fog;\n"
"layout(location=4) in vec4 sx; layout(location=5) in vec4 sy; layout(location=6) in vec4 ta; layout(location=7) in vec4 tb;\n"
"layout(location=8) in vec4 tq; layout(location=9) in vec4 c0; layout(location=10) in vec4 c1; layout(location=11) in vec4 c2; layout(location=12) in vec4 zz;\n"
"layout(location=0) out vec3 o_uvq; layout(location=1) out vec4 o_col; layout(location=2) out float o_fog;\n"
"layout(location=3) flat out vec4 o_sx; layout(location=4) flat out vec4 o_sy; layout(location=5) flat out vec4 o_ta; layout(location=6) flat out vec4 o_tb;\n"
"layout(location=7) flat out vec4 o_tq; layout(location=8) flat out vec4 o_c0; layout(location=9) flat out vec4 o_c1; layout(location=10) flat out vec4 o_c2; layout(location=11) flat out vec4 o_zz;\n"
"layout(set=1, binding=0) uniform VU { float inv_w, inv_h, p0, p1; };\n"
"void main() { gl_Position = vec4(pos.x * 2.0 * inv_w - 1.0, 1.0 - pos.y * 2.0 * inv_h, pos.z, 1.0); o_uvq = uvq; o_col = col; o_fog = fog.x; o_sx = sx; o_sy = sy;\n"
"  o_ta = ta; o_tb = tb; o_tq = tq; o_c0 = c0; o_c1 = c1; o_c2 = c2; o_zz = zz; }\n";
static const char port_hal_glsl_fs[] =
"#version 450\n"
"layout(location=0) in vec3 i_uvq; layout(location=1) in vec4 i_col; layout(location=2) in float i_fog; layout(location=0) out vec4 frag;\n"
"layout(location=3) flat in vec4 i_sx; layout(location=4) flat in vec4 i_sy; layout(location=5) flat in vec4 i_ta; layout(location=6) flat in vec4 i_tb;\n"
"layout(location=7) flat in vec4 i_tq; layout(location=8) flat in vec4 i_c0; layout(location=9) flat in vec4 i_c1; layout(location=10) flat in vec4 i_c2; layout(location=11) flat in vec4 i_zz;\n"
"layout(set=2, binding=0) uniform sampler2D tx;\n"
"layout(set=3, binding=0) uniform FU { int has_tex, tfx, tcc, atst, aref, afail, persp, snap; float tex_w, tex_h, linear, cbias; vec4 fogc; int zero; float inv_scale, p2, inv_scale_y;\n"
"  int wu, wv, umin, umax, vmin, vmax, wp0, wp1; };\n"
"float wrapc(float c, float size, int mode, int mn, int mx) { int i = int(c);\n"
"  if (mode == 0) return float(uint(i) & uint(size - 1.0)); if (mode == 1) return float(clamp(i, 0, int(size) - 1));\n"
"  if (mode == 2) return float(min(max(i, mn), mx)); if (mode == 3) return float((uint(i) & uint(mn)) | uint(mx)); return c; }\n"
"vec2 wrap2(vec2 c, vec2 sz) { return vec2(wrapc(c.x, sz.x, wu, umin, umax), wrapc(c.y, sz.y, wv, vmin, vmax)); }\n"
"float rl(float x, uint z) { return uintBitsToFloat(floatBitsToUint(x) ^ (z & 0x7FFFFFFFu)); }\n"
"float rstep(float x, int d) { return uintBitsToFloat(uint(int(floatBitsToUint(x)) + d)); }\n"
"float rmul(float a, float b, uint z) { if ((z >> 31) != 0u) return a * b; float p = rl(a * b, z); if (p == 0.0) return p; float e = fma(a, b, -p);\n"
"  return (e != 0.0 && (e < 0.0) != (p < 0.0)) ? rstep(p, -1) : p; }\n"
"float rdiv(float a, float b, uint z) { if ((z >> 31) != 0u) return a / b; if (a == 0.0) return 0.0; float A = abs(a), B = abs(b), q = rl(A / B, z);\n"
"  for (int k = 0; k < 4 && q > 0.0 && fma(-q, B, A) < 0.0; k++) q = rl(rstep(q, -1), z);\n"
"  for (int k = 0; k < 4; k++) { float n = rl(rstep(q, 1), z); if (fma(-n, B, A) < 0.0) break; q = n; }\n"
"  return (a < 0.0) != (b < 0.0) ? -q : q; }\n"
"float rsum(float a, float b, out float e, uint z) { float s = rl(a + b, z), bb = rl(s - a, z), ab = rl(s - bb, z);\n"
"  e = rl(a - ab, z) + rl(b - bb, z); return s; }\n"
"float rfma(float d, float t, float c, uint z) { if ((z >> 31) != 0u) return fma(d, t, c); float p = rl(d * t, z), ep = fma(d, t, -p), es, et, e2;\n"
"  float s = rsum(p, c, es, z), t2 = rsum(es, ep, et, z), s2 = rsum(s, t2, e2, z); if (s2 == 0.0) return 0.0;\n"
"  float r = e2 != 0.0 ? e2 : et; return (r != 0.0 && (r < 0.0) != (s2 < 0.0)) ? rstep(s2, -1) : s2; }\n"
"float rcoord(float c, vec4 s, float size, uint z) { return rmul(rdiv(rfma(s.w, rdiv(c, s.y, z), s.z, z), size, z), size, z); }\n"
"float rsub(float a, float b, uint z) { if ((z >> 31) != 0u) return a - b; float e; float s = rsum(a, -b, e, z); if (s == 0.0) return 0.0;\n"
"  return (e != 0.0 && (e < 0.0) != (s < 0.0)) ? rstep(s, -1) : s; }\n"
"float rlerp(float a0, float a1, float a2, vec3 w, uint z) { return rfma(a2, w.z, rfma(a0, w.x, rmul(a1, w.y, z), z), z); }\n"
"float rgour(float a0, float a1, float a2, vec3 w, uint z) { return clamp(trunc(rfma(a1 - a2, w.y, rfma(a0 - a2, w.x, a2, z), z)), 0.0, 255.0); }\n"
"float tzint(vec3 zz, vec3 w, uint z) { float p0 = rl(zz.x * w.x, z), p1 = rl(zz.y * w.y, z), p2 = rl(zz.z * w.z, z), e1, e2;\n"
"  float lo = fma(zz.x, w.x, -p0) + fma(zz.y, w.y, -p1) + fma(zz.z, w.z, -p2); float s = rsum(rsum(p1, p0, e1, z), p2, e2, z);\n"
"  lo += e1 + e2; float n = floor(s); float k = floor(rl(rl(s - n, z) - 0.5, z) + lo) + 1.0; return max(n + k, 0.0); }\n"
"float rbil1(float a, float b, float c, float d, vec2 f, uint z) { float top = rfma(b - a, f.x, a, z), bot = rfma(d - c, f.x, c, z);\n"
"  return clamp(floor(rfma(rsub(bot, top, z), f.y, top, z) + 0.5), 0.0, 255.0); }\n"
"void main() {\n"
"  vec4 c = floor(i_col * 255.0 + cbias); float fogv = floor(i_fog * 255.0 + 0.5); float depth = gl_FragCoord.z; vec3 w = vec3(0.0);\n"
"  if (snap == 3) { uint z = uint(zero) | (wp1 != 0 ? 0x80000000u : 0u); vec2 p = gl_FragCoord.xy * vec2(inv_scale, inv_scale_y);\n"
"    float dx = rsub(p.x, i_sx.x, z), dy = rsub(p.y, i_sx.y, z);\n"
"    w.x = rmul(i_sy.w, rmul(i_sy.z, rfma(i_sx.z, dx, rmul(i_sx.w, dy, z), z), z), z);\n"
"    w.y = rmul(i_sy.w, rmul(i_sy.z, rfma(i_sy.x, dx, rmul(i_sy.y, dy, z), z), z), z);\n"
"    w.z = rsub(rsub(1.0, w.x, z), w.y, z);\n"
"    if (w.x < -1.0e-4 || w.y < -1.0e-4 || w.z < -1.0e-4) discard;\n"
"    c = vec4(rgour(i_c0.x, i_c1.x, i_c2.x, w, z), rgour(i_c0.y, i_c1.y, i_c2.y, w, z), rgour(i_c0.z, i_c1.z, i_c2.z, w, z), rgour(i_c0.w, i_c1.w, i_c2.w, w, z));\n"
"    fogv = rgour(i_ta.w, i_tb.w, i_tq.w, w, z);\n"
"    depth = clamp(tzint(i_zz.xyz, w, z) * p2, 0.0, 1.0); }\n"
"  vec4 o = c;\n"
"  if (has_tex != 0) {\n"
"    vec2 uv = persp != 0 ? i_uvq.xy / i_uvq.z : i_uvq.xy; vec2 sz = vec2(tex_w, tex_h);\n"
"    vec2 ts = uv * sz;\n"
"    if (snap == 3) { uint z = uint(zero) | (wp1 != 0 ? 0x80000000u : 0u);\n"
"      if (persp != 0) { float q = rlerp(i_tq.x, i_tq.y, i_tq.z, w, z); q = abs(q) > 1.0e-8 ? q : 1.0; float iq = rdiv(1.0, q, z);\n"
"        ts = vec2(rmul(rmul(rlerp(i_ta.x, i_ta.y, i_ta.z, w, z), iq, z), sz.x, z), rmul(rmul(rlerp(i_tb.x, i_tb.y, i_tb.z, w, z), iq, z), sz.y, z)); }\n"
"      else ts = vec2(float(uint(int(trunc(rlerp(i_ta.x, i_ta.y, i_ta.z, w, z)))) & 0xFFFFu), float(uint(int(trunc(rlerp(i_tb.x, i_tb.y, i_tb.z, w, z)))) & 0xFFFFu)) / 16.0; }\n"
"    if (snap == 2) { vec2 px = gl_FragCoord.xy * vec2(inv_scale, inv_scale_y); uint z = uint(zero) | (wp1 != 0 ? 0x80000000u : 0u);\n"
"      ts = vec2(rcoord(px.x - i_sx.x, i_sx, tex_w, z), rcoord(px.y - i_sy.x, i_sy, tex_h, z)); }\n"
"    vec2 tc = snap == 1 ? floor(floor(ts * 16.0 + 0.5) / 16.0) : snap >= 2 ? trunc(ts) : floor(ts);\n"
"    vec4 t;\n"
"    if (linear > 1.5) {\n"
"      uint z = uint(zero) | (wp1 != 0 ? 0x80000000u : 0u); vec2 p = snap >= 2 ? vec2(rsub(ts.x, 0.5, z), rsub(ts.y, 0.5, z)) : ts - 0.5; vec2 ij = floor(p);\n"
"      vec2 f = snap >= 2 ? vec2(rsub(p.x, ij.x, z), rsub(p.y, ij.y, z)) : p - ij;\n"
"      vec4 a = texture(tx, (wrap2(ij, sz) + 0.5) / sz) * 255.0;\n"
"      vec4 b = texture(tx, (wrap2(ij + vec2(1.0,0.0), sz) + 0.5) / sz) * 255.0;\n"
"      vec4 c0 = texture(tx, (wrap2(ij + vec2(0.0,1.0), sz) + 0.5) / sz) * 255.0;\n"
"      vec4 d = texture(tx, (wrap2(ij + vec2(1.0,1.0), sz) + 0.5) / sz) * 255.0;\n"
"      t = snap >= 2 ? vec4(rbil1(a.x, b.x, c0.x, d.x, f, z), rbil1(a.y, b.y, c0.y, d.y, f, z), rbil1(a.z, b.z, c0.z, d.z, f, z), rbil1(a.w, b.w, c0.w, d.w, f, z))\n"
"                    : floor(mix(mix(a,b,f.x),mix(c0,d,f.x),f.y) + 0.5);\n"
"    } else t = floor(texture(tx, linear != 0.0 ? uv : (wrap2(tc, sz) + (wp0 > 1 ? clamp(ts - tc, 0.0, 0.999) : vec2(0.5))) / sz) * 255.0 + 0.5);\n"
"    if (tfx == 0) { o.rgb = min(floor(t.rgb * c.rgb / 128.0), 255.0); o.a = tcc != 0 ? min(floor(t.a * c.a / 128.0), 255.0) : c.a; }\n"
"    else if (tfx == 1) { o.rgb = t.rgb; o.a = tcc != 0 ? t.a : c.a; }\n"
"    else { o.rgb = min(floor(t.rgb * c.rgb / 128.0) + c.a, 255.0); o.a = tcc != 0 ? (tfx == 2 ? min(t.a + c.a, 255.0) : t.a) : c.a; }\n"
"  }\n"
"  if (fogc.w != 0.0) { float f = fogv; o.rgb = floor(f * o.rgb / 256.0) + floor((255.0 - f) * fogc.rgb / 256.0); }\n"
"  float a = o.a, r = float(aref); bool pass = true;\n"
"  if (atst == 0) pass = false; else if (atst == 2) pass = a < r; else if (atst == 3) pass = a <= r;\n"
"  else if (atst == 4) pass = a == r; else if (atst == 5) pass = a >= r; else if (atst == 6) pass = a > r; else if (atst == 7) pass = a != r;\n"
"  if (!pass && (afail == 0 || afail == 2)) discard;\n"
"  frag = vec4(o.rgb / 255.0, min(o.a / 128.0, 1.0)); gl_FragDepth = depth; }\n";

/* P143 field weave on the GPU (probe.cpp weave_fields, P58, at render scale N): output line L (of 2 x field lines, N rows
 * each) takes the newer field (cur) where L & 1 == parity, else the older field (oth); mode 1 (adaptive) replaces an
 * older-field pixel outside the newer field's neighbouring lines by more than 24 on any channel with their rounded
 * mean. prog: the fields were drawn at N x 2N (render scale N >= 2), so each already covers every output row. The game
 * draws the same geometry into both field buffers (no half-line offset; vertex y identical across fields, P143), so a
 * field is shown unshifted: mode 0 still interleaves the two buffers by line, the other modes show the newest alone. Full-screen triangle; alpha forced opaque. */
static const char port_hal_weave_msl[] =
"#include <metal_stdlib>\n"
"using namespace metal;\n"
"struct WOut { float4 pos [[position]]; };\n"
"struct WU { int scale, parity, mode, lines, has_oth, prog, dmode, p3; };\n"
"vertex WOut weave_vs(uint vid [[vertex_id]]) { float2 p = float2(float((vid << 1) & 2), float(vid & 2)); WOut o;\n"
"  o.pos = float4(p.x * 2.0 - 1.0, 1.0 - p.y * 2.0, 0.0, 1.0); return o; }\n"
"fragment float4 weave_fs(WOut i [[stage_in]], constant WU &u [[buffer(0)]], texture2d<float> cur [[texture(0)]], texture2d<float> oth [[texture(1)]],\n"
"                         sampler s0 [[sampler(0)]], sampler s1 [[sampler(1)]]) {\n"
"  uint2 o = uint2(i.pos.xy); uint n = uint(u.scale), line = o.y / n, sub = o.y - line * n, k = line >> 1, par = uint(u.parity);\n"
"  if (u.prog != 0) { bool usecur = u.dmode != 0 || u.has_oth == 0 || (line & 1u) == par; uint fp = usecur ? par : par ^ 1u;\n"
"    (void)fp; return float4((usecur ? cur.read(uint2(o.x, o.y)) : oth.read(uint2(o.x, o.y))).rgb, 1.0); }\n"
"  if ((line & 1u) == par || u.has_oth == 0) return float4(cur.read(uint2(o.x, k * n + sub)).rgb, 1.0);\n"
"  float4 ov = oth.read(uint2(o.x, k * n + sub));\n"
"  if (u.mode == 1) { uint last = uint(u.lines) - 1u, ka = par != 0u ? (k > 0u ? k - 1u : 0u) : k, kb = par != 0u ? k : min(k + 1u, last);\n"
"    float3 a = floor(cur.read(uint2(o.x, ka * n + sub)).rgb * 255.0 + 0.5), b = floor(cur.read(uint2(o.x, kb * n + sub)).rgb * 255.0 + 0.5);\n"
"    float3 v = floor(ov.rgb * 255.0 + 0.5);\n"
"    if (any(v < min(a, b) - 24.0) || any(v > max(a, b) + 24.0)) return float4(floor((a + b + 1.0) / 2.0) / 255.0, 1.0); }\n"
"  return float4(ov.rgb, 1.0); }\n";
static const char port_hal_weave_glsl_vs[] =
"#version 450\n"
"void main() { vec2 p = vec2(float((gl_VertexIndex << 1) & 2), float(gl_VertexIndex & 2)); gl_Position = vec4(p.x * 2.0 - 1.0, 1.0 - p.y * 2.0, 0.0, 1.0); }\n";
static const char port_hal_weave_glsl_fs[] =
"#version 450\n"
"layout(location=0) out vec4 frag;\n"
"layout(set=2, binding=0) uniform sampler2D cur; layout(set=2, binding=1) uniform sampler2D oth;\n"
"layout(set=3, binding=0) uniform WU { int scale, parity, mode, lines, has_oth, prog, dmode, p3; };\n"
"void main() { uvec2 o = uvec2(gl_FragCoord.xy); uint n = uint(scale), line = o.y / n, sub = o.y - line * n, k = line >> 1, par = uint(parity);\n"
"  if (prog != 0) { bool usecur = dmode != 0 || has_oth == 0 || (line & 1u) == par; uint fp = usecur ? par : par ^ 1u;\n"
"    frag = vec4((usecur ? texelFetch(cur, ivec2(o.x, o.y), 0) : texelFetch(oth, ivec2(o.x, o.y), 0)).rgb, 1.0); return; }\n"
"  if ((line & 1u) == par || has_oth == 0) { frag = vec4(texelFetch(cur, ivec2(o.x, k * n + sub), 0).rgb, 1.0); return; }\n"
"  vec4 ov = texelFetch(oth, ivec2(o.x, k * n + sub), 0);\n"
"  if (mode == 1) { uint last = uint(lines) - 1u, ka = par != 0u ? (k > 0u ? k - 1u : 0u) : k, kb = par != 0u ? k : min(k + 1u, last);\n"
"    vec3 a = floor(texelFetch(cur, ivec2(o.x, ka * n + sub), 0).rgb * 255.0 + 0.5), b = floor(texelFetch(cur, ivec2(o.x, kb * n + sub), 0).rgb * 255.0 + 0.5);\n"
"    vec3 v = floor(ov.rgb * 255.0 + 0.5);\n"
"    if (any(lessThan(v, min(a, b) - 24.0)) || any(greaterThan(v, max(a, b) + 24.0))) { frag = vec4(floor((a + b + 1.0) / 2.0) / 255.0, 1.0); return; } }\n"
"  frag = vec4(ov.rgb, 1.0); }\n";

#ifdef PORT_HAL_HAVE_SPIRV
#include "port_hal_spirv.h"   /* generated: port_hal_vs_spv[], port_hal_fs_spv[] */
#endif

#endif
