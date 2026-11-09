$input v_uvq, v_col
#include <bgfx_shader.sh>
// Same maths as port/shims/port_hal_shaders.h. u_f0 = has_tex, tfx, tcc, atst; u_f1 = aref, afail, persp, sprite; u_f2 = tex_w, tex_h, linear
SAMPLER2D(s_tex, 0);
uniform vec4 u_f0;
uniform vec4 u_f1;
uniform vec4 u_f2;
void main() {
  vec4 c = floor(v_col * 255.0 + 0.01); vec4 o = c;
  if (u_f0.x > 0.5) {
    vec2 uv = u_f1.z > 0.5 ? v_uvq.xy / v_uvq.z : v_uvq.xy; vec2 sz = u_f2.xy;
    vec2 tc = u_f1.w > 0.5 ? floor(floor(uv * sz * 16.0 + 0.5) / 16.0) : floor(uv * sz);
    vec4 t = floor(texture2D(s_tex, u_f2.z > 0.5 ? uv : (tc + 0.5) / sz) * 255.0 + 0.5);
    if (u_f0.y < 0.5) { o.rgb = min(floor(t.rgb * c.rgb / 128.0), 255.0); o.a = u_f0.z > 0.5 ? min(floor(t.a * c.a / 128.0), 255.0) : c.a; }
    else if (u_f0.y < 1.5) { o.rgb = t.rgb; o.a = u_f0.z > 0.5 ? t.a : c.a; }
    else { o.rgb = min(floor(t.rgb * c.rgb / 128.0) + c.a, 255.0); o.a = u_f0.z > 0.5 ? (u_f0.y < 2.5 ? min(t.a + c.a, 255.0) : t.a) : c.a; }
  }
  float a = o.a; float r = u_f1.x; int at = int(u_f0.w + 0.5); bool pass = true;
  if (at == 0) pass = false; else if (at == 2) pass = a < r; else if (at == 3) pass = a <= r;
  else if (at == 4) pass = a == r; else if (at == 5) pass = a >= r; else if (at == 6) pass = a > r; else if (at == 7) pass = a != r;
  if (!pass && (u_f1.y < 0.5 || (u_f1.y > 1.5 && u_f1.y < 2.5))) discard;
  gl_FragColor = vec4(o.rgb / 255.0, min(o.a / 128.0, 1.0));
}
