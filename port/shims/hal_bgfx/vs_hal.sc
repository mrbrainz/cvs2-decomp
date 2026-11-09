$input a_position, a_texcoord0, a_color0
$output v_uvq, v_col
#include <bgfx_shader.sh>
uniform vec4 u_vinfo; // inv_w, inv_h
void main() {
  gl_Position = vec4(a_position.x * 2.0 * u_vinfo.x - 1.0, 1.0 - a_position.y * 2.0 * u_vinfo.y, a_position.z, 1.0);
  v_uvq = a_texcoord0; v_col = a_color0;
}
