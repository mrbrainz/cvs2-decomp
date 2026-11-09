/* OpenGL 4.1 core backend for the renderer HAL (P23 spike), context from SDL3 (hidden window when headless).
 * Same GS maths as host_gpu_sdl3.c; the GLSL is port_hal_glsl_* with the Vulkan set/binding layout rewritten
 * to plain uniforms. macOS caps OpenGL at 4.1 and deprecates it; this backend exists to measure that option. */
#include "port_hal.h"

#ifdef PORT_HAVE_GL
#define GL_SILENCE_DEPRECATION
#include <SDL3/SDL.h>
#ifdef __APPLE__
#include <OpenGL/gl3.h>
#else
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEX 4096
typedef struct GVtx { float x, y, z, u, v, q; uint8_t rgba[4]; } GVtx;

static SDL_Window *win;
static SDL_GLContext ctx;
static GLuint prog, vao, vbo, fbo, rt, rtz, dummy;
static GLint u_vinfo, u_f0, u_f1, u_f2;
static GLuint texs[MAX_TEX]; static int tws[MAX_TEX], ths[MAX_TEX];
static int vw, vh, W, H; static float scale = 1;
static GVtx *vb; static size_t vcap;

static const char *vs_src =
"#version 410 core\n"
"layout(location=0) in vec3 pos; layout(location=1) in vec3 uvq; layout(location=2) in vec4 col;\n"
"out vec3 o_uvq; out vec4 o_col; uniform vec4 u_vinfo;\n"
"void main() { gl_Position = vec4(pos.x * 2.0 * u_vinfo.x - 1.0, 1.0 - pos.y * 2.0 * u_vinfo.y, pos.z * 2.0 - 1.0, 1.0); o_uvq = uvq; o_col = col; }\n";
static const char *fs_src =
"#version 410 core\n"
"in vec3 o_uvq; in vec4 o_col; out vec4 frag; uniform sampler2D tx; uniform ivec4 u_f0; uniform ivec4 u_f1; uniform vec4 u_f2;\n"
"void main() {\n"
"  vec4 c = floor(o_col * 255.0 + 0.01); vec4 o = c;\n"
"  if (u_f0.x != 0) {\n"
"    vec2 uv = u_f1.z != 0 ? o_uvq.xy / o_uvq.z : o_uvq.xy; vec2 sz = u_f2.xy;\n"
"    vec2 tc = u_f1.w != 0 ? floor(floor(uv * sz * 16.0 + 0.5) / 16.0) : floor(uv * sz);\n"
"    vec4 t = floor(texture(tx, u_f2.z != 0.0 ? uv : (tc + 0.5) / sz) * 255.0 + 0.5);\n"
"    if (u_f0.y == 0) { o.rgb = min(floor(t.rgb * c.rgb / 128.0), 255.0); o.a = u_f0.z != 0 ? min(floor(t.a * c.a / 128.0), 255.0) : c.a; }\n"
"    else if (u_f0.y == 1) { o.rgb = t.rgb; o.a = u_f0.z != 0 ? t.a : c.a; }\n"
"    else { o.rgb = min(floor(t.rgb * c.rgb / 128.0) + c.a, 255.0); o.a = u_f0.z != 0 ? (u_f0.y == 2 ? min(t.a + c.a, 255.0) : t.a) : c.a; }\n"
"  }\n"
"  float a = o.a, r = float(u_f1.x); int at = u_f0.w; bool pass = true;\n"
"  if (at == 0) pass = false; else if (at == 2) pass = a < r; else if (at == 3) pass = a <= r;\n"
"  else if (at == 4) pass = a == r; else if (at == 5) pass = a >= r; else if (at == 6) pass = a > r; else if (at == 7) pass = a != r;\n"
"  if (!pass && (u_f1.y == 0 || u_f1.y == 2)) discard;\n"
"  frag = vec4(o.rgb / 255.0, min(o.a / 128.0, 1.0)); }\n";

static GLuint sh(GLenum t, const char *src) {
    GLuint s = glCreateShader(t); glShaderSource(s, 1, &src, NULL); glCompileShader(s);
    GLint ok; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) { char log[1024]; glGetShaderInfoLog(s, sizeof log, NULL, log); fprintf(stderr, "[hal-gl] shader: %s\n", log); }
    return s;
}

static bool g_create(const PortHalTargetDesc *d) {
    vw = d->width; vh = d->height; scale = d->render_scale > 0 ? d->render_scale : 1;
    W = (int)lroundf(vw * scale); H = (int)lroundf(vh * scale);
    if (!SDL_Init(SDL_INIT_VIDEO)) { fprintf(stderr, "[hal-gl] SDL_Init: %s\n", SDL_GetError()); return false; }
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4); SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
    win = SDL_CreateWindow(d->window_title ? d->window_title : "CVS2", W, H, SDL_WINDOW_OPENGL | (d->headless ? SDL_WINDOW_HIDDEN : 0));
    if (!win || !(ctx = SDL_GL_CreateContext(win))) { fprintf(stderr, "[hal-gl] context: %s\n", SDL_GetError()); return false; }
    prog = glCreateProgram();
    glAttachShader(prog, sh(GL_VERTEX_SHADER, vs_src)); glAttachShader(prog, sh(GL_FRAGMENT_SHADER, fs_src));
    glLinkProgram(prog); glUseProgram(prog);
    u_vinfo = glGetUniformLocation(prog, "u_vinfo"); u_f0 = glGetUniformLocation(prog, "u_f0");
    u_f1 = glGetUniformLocation(prog, "u_f1"); u_f2 = glGetUniformLocation(prog, "u_f2");
    glUniform1i(glGetUniformLocation(prog, "tx"), 0);
    glGenVertexArrays(1, &vao); glBindVertexArray(vao);
    glGenBuffers(1, &vbo); glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glEnableVertexAttribArray(0); glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(GVtx), (void *)0);
    glEnableVertexAttribArray(1); glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(GVtx), (void *)12);
    glEnableVertexAttribArray(2); glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(GVtx), (void *)24);
    glGenTextures(1, &rt); glBindTexture(GL_TEXTURE_2D, rt); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, W, H, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glGenRenderbuffers(1, &rtz); glBindRenderbuffer(GL_RENDERBUFFER, rtz); glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT32F, W, H);
    glGenFramebuffers(1, &fbo); glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, rt, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rtz);
    uint32_t white = 0xFFFFFFFFu;
    glGenTextures(1, &dummy); glBindTexture(GL_TEXTURE_2D, dummy); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &white);
    return glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
}

static void g_destroy(void) {
    for (int i = 0; i < MAX_TEX; i++) if (texs[i]) { glDeleteTextures(1, &texs[i]); texs[i] = 0; }
    SDL_GL_DestroyContext(ctx); SDL_DestroyWindow(win); win = NULL;
}
static const char *g_driver(void) { return (const char *)glGetString(GL_VERSION); }

static uint32_t g_tex_create(int w, int h, const uint32_t *rgba) {
    int i = 1; while (i < MAX_TEX && texs[i]) i++;
    if (i >= MAX_TEX) return 0;
    glGenTextures(1, &texs[i]); glBindTexture(GL_TEXTURE_2D, texs[i]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    tws[i] = w; ths[i] = h;
    return (uint32_t)i;
}
static void g_tex_update(uint32_t h, const uint32_t *rgba) {
    if (h && h < MAX_TEX && texs[h]) { glBindTexture(GL_TEXTURE_2D, texs[h]); glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, tws[h], ths[h], GL_RGBA, GL_UNSIGNED_BYTE, rgba); }
}
static void g_tex_destroy(uint32_t h) { if (h && h < MAX_TEX && texs[h]) { glDeleteTextures(1, &texs[h]); texs[h] = 0; } }

static void g_begin(bool clear, uint32_t c) {
    glBindFramebuffer(GL_FRAMEBUFFER, fbo); glViewport(0, 0, W, H);
    glDisable(GL_SCISSOR_TEST); glColorMask(1, 1, 1, 1); glDepthMask(1);
    glClearColor((c & 0xFF) / 255.f, ((c >> 8) & 0xFF) / 255.f, ((c >> 16) & 0xFF) / 255.f, fminf(1.f, (c >> 24) / 128.f));
    glClearDepth(0.0);
    glClear((clear ? GL_COLOR_BUFFER_BIT : 0) | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_SCISSOR_TEST); glEnable(GL_DEPTH_TEST); glEnable(GL_BLEND);
    glUseProgram(prog); glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glUniform4f(u_vinfo, 1.f / vw, 1.f / vh, 0, 0);
}

static GLenum gfac(int c, int k, int csel) {
    GLenum C = csel == 0 ? GL_SRC_ALPHA : csel == 1 ? GL_DST_ALPHA : GL_CONSTANT_COLOR;
    GLenum IC = csel == 0 ? GL_ONE_MINUS_SRC_ALPHA : csel == 1 ? GL_ONE_MINUS_DST_ALPHA : GL_ONE_MINUS_CONSTANT_COLOR;
    if (c == 0) return k ? GL_ONE : GL_ZERO;
    if (c > 0) return k ? GL_ONE : C;
    return k ? IC : C;
}

static void g_draw(const PortHalBatch *b) {
    const PortHalState *st = &b->state;
    size_t n = b->prim == PORT_HAL_SPRITES ? b->count / 2 * 6 : b->count;
    if (n > vcap) { vcap = n * 2; vb = realloc(vb, vcap * sizeof *vb); }
    GVtx *o = vb;
#define EM(X, Y, Z, U, V, Q, C) do { o->x = X; o->y = Y; o->z = Z; o->u = U; o->v = V; o->q = Q; \
        o->rgba[0] = (C)->r; o->rgba[1] = (C)->g; o->rgba[2] = (C)->b; o->rgba[3] = (C)->a; o++; } while (0)
    if (b->prim == PORT_HAL_SPRITES) {
        for (uint32_t i = 0; i + 1 < b->count; i += 2) {
            const PortHalVertex *a = &b->vertices[i], *c = &b->vertices[i + 1];
            EM(a->x, a->y, c->z, a->u, a->v, 1, c); EM(c->x, a->y, c->z, c->u, a->v, 1, c); EM(a->x, c->y, c->z, a->u, c->v, 1, c);
            EM(c->x, a->y, c->z, c->u, a->v, 1, c); EM(c->x, c->y, c->z, c->u, c->v, 1, c); EM(a->x, c->y, c->z, a->u, c->v, 1, c);
        }
    } else for (uint32_t i = 0; i < b->count; i++) { const PortHalVertex *v = &b->vertices[i]; EM(v->x, v->y, v->z, v->u, v->v, v->q, v); }
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(n * sizeof *vb), vb, GL_STREAM_DRAW);
    uint32_t m = st->colour_mask;
    glColorMask((m & 0xFF) != 0xFF, ((m >> 8) & 0xFF) != 0xFF, ((m >> 16) & 0xFF) != 0xFF, (m >> 24) != 0xFF && st->afail != 3);
    static const GLenum zf[4] = { GL_NEVER, GL_ALWAYS, GL_GEQUAL, GL_GREATER };
    glDepthFunc(zf[st->ztst & 3]); glDepthMask(st->zwrite ? GL_TRUE : GL_FALSE);
    if (st->blend) {
        int cs = (st->blend_a == 0) - (st->blend_b == 0), ks = st->blend_d == 0;
        int cd = (st->blend_a == 1) - (st->blend_b == 1), kd = st->blend_d == 1;
        glBlendFuncSeparate(gfac(cs, ks, st->blend_c), gfac(cd, kd, st->blend_c), GL_ONE, GL_ZERO);
        glBlendEquationSeparate((cs < 0 && !ks) ? GL_FUNC_REVERSE_SUBTRACT : (cd < 0 && !kd) ? GL_FUNC_SUBTRACT : GL_FUNC_ADD, GL_FUNC_ADD);
        if (st->blend_c == 2) { float f = fminf(1.f, st->blend_fix / 128.f); glBlendColor(f, f, f, f); }
    } else { glBlendFuncSeparate(GL_ONE, GL_ZERO, GL_ONE, GL_ZERO); glBlendEquation(GL_FUNC_ADD); }
    /* GL scissor origin is bottom-left; the target is drawn y-up (NDC), so row y of the frame is GL row H-1-y. */
    int x0 = (int)floorf(st->sx0 * scale), y0 = (int)floorf(st->sy0 * scale);
    int x1 = (int)ceilf((st->sx1 + 1) * scale), y1 = (int)ceilf((st->sy1 + 1) * scale);
    if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0; if (x1 > W) x1 = W; if (y1 > H) y1 = H;
    if (x1 <= x0 || y1 <= y0) return;
    glScissor(x0, H - y1, x1 - x0, y1 - y0);
    bool has = st->texture && st->texture < MAX_TEX && texs[st->texture];
    glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, has ? texs[st->texture] : dummy);
    GLint f = st->linear ? GL_LINEAR : GL_NEAREST;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, f); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, f);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, st->clamp_u ? GL_CLAMP_TO_EDGE : GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, st->clamp_v ? GL_CLAMP_TO_EDGE : GL_REPEAT);
    glUniform4i(u_f0, has, st->tfx, st->tcc, st->atst);
    glUniform4i(u_f1, st->aref, st->afail, st->perspective, b->prim == PORT_HAL_SPRITES);
    glUniform4f(u_f2, has ? (float)tws[st->texture] : 1.f, has ? (float)ths[st->texture] : 1.f, st->linear ? 1.f : 0.f, 0);
    glDrawArrays(GL_TRIANGLES, 0, (GLsizei)n);
}

static void g_end(uint32_t *out, int *ow, int *oh) {
    if (out) {
        uint8_t *p = malloc((size_t)W * H * 4);
        glReadPixels(0, 0, W, H, GL_RGBA, GL_UNSIGNED_BYTE, p);   /* bottom-up: flip rows */
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
            const uint8_t *s = p + ((size_t)(H - 1 - y) * W + x) * 4;
            uint32_t a = (uint32_t)lroundf(s[3] * 128.0f / 255.0f);
            out[(size_t)y * W + x] = (uint32_t)s[0] | (uint32_t)s[1] << 8 | (uint32_t)s[2] << 16 | a << 24;
        }
        free(p);
        if (ow) *ow = W;
        if (oh) *oh = H;
    } else glFinish();
}

static const PortHalGpu gl_gpu = { "gl41", g_create, g_destroy, g_driver, g_tex_create, g_tex_update, g_tex_destroy, g_begin, g_draw, g_end };
const PortHalGpu *port_hal_gpu_gl(void) { return &gl_gpu; }
#endif
