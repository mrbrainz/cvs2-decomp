// bgfx backend for the renderer HAL (P23 spike). Same GS maths as host_gpu_sdl3.c (shaders in hal_bgfx/*.sc,
// compiled by bgfx's shaderc into port/build/hal_bgfx/*.bin as C arrays). Headless: renders into an offscreen
// framebuffer and reads it back with a blit to a READ_BACK texture.
#include "port_hal.h"

#ifdef PORT_HAVE_BGFX
#include <bgfx/bgfx.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

#include "vs_hal_metal.bin"
#include "fs_hal_metal.bin"

namespace {
struct Vtx { float x, y, z, u, v, q; uint32_t rgba; };
bgfx::VertexLayout layout;
bgfx::ProgramHandle prog = BGFX_INVALID_HANDLE;
bgfx::UniformHandle u_vinfo, u_f0, u_f1, u_f2, s_tex;
bgfx::TextureHandle rt, rtz, rb, dummy;
bgfx::FrameBufferHandle fb = BGFX_INVALID_HANDLE;
std::vector<bgfx::TextureHandle> texs(1, bgfx::TextureHandle{bgfx::kInvalidHandle});
std::vector<int> tw(1), th(1);
int vw, vh, W, H;
float scale = 1;
bool clear_next; uint32_t clear_rgba;
uint16_t view = 0;
std::vector<uint32_t> readbuf;

uint64_t blend_factor(int c, int k, int csel) {
    uint64_t C = csel == 0 ? BGFX_STATE_BLEND_SRC_ALPHA : csel == 1 ? BGFX_STATE_BLEND_DST_ALPHA : BGFX_STATE_BLEND_FACTOR;
    uint64_t IC = csel == 0 ? BGFX_STATE_BLEND_INV_SRC_ALPHA : csel == 1 ? BGFX_STATE_BLEND_INV_DST_ALPHA : BGFX_STATE_BLEND_INV_FACTOR;
    if (c == 0) return k ? BGFX_STATE_BLEND_ONE : BGFX_STATE_BLEND_ZERO;
    if (c > 0) return k ? BGFX_STATE_BLEND_ONE : C;
    return k ? IC : C;
}

bool create(const PortHalTargetDesc *d) {
    vw = d->width; vh = d->height; scale = d->render_scale > 0 ? d->render_scale : 1;
    W = (int)lroundf(vw * scale); H = (int)lroundf(vh * scale);
    bgfx::renderFrame();   // single-threaded mode: no render thread
    bgfx::Init init;
    init.type = bgfx::RendererType::Metal;
    init.swapChain.nwh = nullptr;   // headless device
    init.swapChain.width = 0; init.swapChain.height = 0;   // headless needs a 0x0 backbuffer
    init.reset = BGFX_RESET_NONE;
    if (!bgfx::init(init)) { fprintf(stderr, "[hal-bgfx] init failed\n"); return false; }
    layout.begin().add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float).add(bgfx::Attrib::TexCoord0, 3, bgfx::AttribType::Float)
        .add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Uint8, true).end();
    bgfx::ShaderHandle vsh = bgfx::createShader(bgfx::makeRef(vs_hal_metal, sizeof vs_hal_metal));
    bgfx::ShaderHandle fsh = bgfx::createShader(bgfx::makeRef(fs_hal_metal, sizeof fs_hal_metal));
    prog = bgfx::createProgram(vsh, fsh, true);
    u_vinfo = bgfx::createUniform("u_vinfo", bgfx::UniformType::Vec4);
    u_f0 = bgfx::createUniform("u_f0", bgfx::UniformType::Vec4);
    u_f1 = bgfx::createUniform("u_f1", bgfx::UniformType::Vec4);
    u_f2 = bgfx::createUniform("u_f2", bgfx::UniformType::Vec4);
    s_tex = bgfx::createUniform("s_tex", bgfx::UniformType::Sampler);
    rt = bgfx::createTexture2D((uint16_t)W, (uint16_t)H, false, 1, bgfx::TextureFormat::RGBA8, BGFX_TEXTURE_RT);
    rtz = bgfx::createTexture2D((uint16_t)W, (uint16_t)H, false, 1, bgfx::TextureFormat::D32F, BGFX_TEXTURE_RT_WRITE_ONLY);
    bgfx::TextureHandle att[2] = {rt, rtz};
    fb = bgfx::createFrameBuffer(2, att, false);
    rb = bgfx::createTexture2D((uint16_t)W, (uint16_t)H, false, 1, bgfx::TextureFormat::RGBA8, BGFX_TEXTURE_READ_BACK | BGFX_TEXTURE_BLIT_DST);
    uint32_t white = 0xFFFFFFFFu;
    dummy = bgfx::createTexture2D(1, 1, false, 1, bgfx::TextureFormat::RGBA8, 0, bgfx::copy(&white, 4));
    readbuf.resize((size_t)W * H);
    return bgfx::isValid(prog) && bgfx::isValid(fb);
}

void destroy() {
    for (auto &t : texs) if (bgfx::isValid(t)) bgfx::destroy(t);
    texs.assign(1, bgfx::TextureHandle{bgfx::kInvalidHandle}); tw.assign(1, 0); th.assign(1, 0);
    bgfx::destroy(fb); bgfx::destroy(rb); bgfx::destroy(dummy); bgfx::destroy(prog);
    bgfx::destroy(u_vinfo); bgfx::destroy(u_f0); bgfx::destroy(u_f1); bgfx::destroy(u_f2); bgfx::destroy(s_tex);
    bgfx::shutdown();
}

const char *driver() { return bgfx::getRendererName(bgfx::getRendererType()); }

uint32_t tex_create(int w, int h, const uint32_t *rgba) {
    bgfx::TextureHandle t = bgfx::createTexture2D((uint16_t)w, (uint16_t)h, false, 1, bgfx::TextureFormat::RGBA8, 0, bgfx::copy(rgba, (uint32_t)(w * h * 4)));
    texs.push_back(t); tw.push_back(w); th.push_back(h);
    return (uint32_t)(texs.size() - 1);
}
void tex_update(uint32_t h, const uint32_t *rgba) {
    if (h < texs.size()) bgfx::updateTexture2D(texs[h], 0, 0, 0, 0, (uint16_t)tw[h], (uint16_t)th[h], bgfx::copy(rgba, (uint32_t)(tw[h] * th[h] * 4)));
}
void tex_destroy(uint32_t h) { if (h < texs.size() && bgfx::isValid(texs[h])) { bgfx::destroy(texs[h]); texs[h] = BGFX_INVALID_HANDLE; } }

void begin_frame(bool clear, uint32_t rgba) {
    clear_next = clear; clear_rgba = rgba;
    bgfx::setViewFrameBuffer(view, fb);
    bgfx::setViewRect(view, 0, 0, (uint16_t)W, (uint16_t)H);
    bgfx::setViewMode(view, bgfx::ViewMode::Sequential);
    uint32_t a = (uint32_t)fminf(255.f, (rgba >> 24) * 255.f / 128.f);
    uint32_t c = (rgba & 0xFF) << 24 | ((rgba >> 8) & 0xFF) << 16 | ((rgba >> 16) & 0xFF) << 8 | a;   // bgfx clear = 0xRRGGBBAA
    bgfx::setViewClear(view, (clear ? BGFX_CLEAR_COLOR : 0) | BGFX_CLEAR_DEPTH, c, 0.0f, 0);
    bgfx::touch(view);
}

void draw(const PortHalBatch *b) {
    const PortHalState *st = &b->state;
    uint32_t n = b->prim == PORT_HAL_SPRITES ? b->count / 2 * 6 : b->count;
    if (bgfx::getAvailTransientVertexBuffer(n, layout) < n) return;
    bgfx::TransientVertexBuffer tvb;
    bgfx::allocTransientVertexBuffer(&tvb, n, layout);
    Vtx *o = (Vtx *)tvb.data;
    auto emit = [&](float x, float y, float z, float u, float v, float q, const PortHalVertex *c) {
        o->x = x; o->y = y; o->z = z; o->u = u; o->v = v; o->q = q;
        o->rgba = (uint32_t)c->r | (uint32_t)c->g << 8 | (uint32_t)c->b << 16 | (uint32_t)c->a << 24; o++;
    };
    if (b->prim == PORT_HAL_SPRITES) {
        for (uint32_t i = 0; i + 1 < b->count; i += 2) {
            const PortHalVertex *a = &b->vertices[i], *c = &b->vertices[i + 1];
            emit(a->x, a->y, c->z, a->u, a->v, 1, c); emit(c->x, a->y, c->z, c->u, a->v, 1, c); emit(a->x, c->y, c->z, a->u, c->v, 1, c);
            emit(c->x, a->y, c->z, c->u, a->v, 1, c); emit(c->x, c->y, c->z, c->u, c->v, 1, c); emit(a->x, c->y, c->z, a->u, c->v, 1, c);
        }
    } else {
        for (uint32_t i = 0; i < b->count; i++) { const PortHalVertex *v = &b->vertices[i]; emit(v->x, v->y, v->z, v->u, v->v, v->q, v); }
    }
    uint64_t state = BGFX_STATE_PT_TRISTRIP & 0;   // triangle list
    uint32_t m = st->colour_mask;
    if ((m & 0xFFFFFF) != 0xFFFFFF) state |= BGFX_STATE_WRITE_RGB;
    if ((m >> 24) != 0xFF && st->afail != 3) state |= BGFX_STATE_WRITE_A;
    static const uint64_t zt[4] = { BGFX_STATE_DEPTH_TEST_NEVER, BGFX_STATE_DEPTH_TEST_ALWAYS, BGFX_STATE_DEPTH_TEST_GEQUAL, BGFX_STATE_DEPTH_TEST_GREATER };
    state |= zt[st->ztst & 3];
    if (st->zwrite) state |= BGFX_STATE_WRITE_Z;
    uint32_t rgba_factor = 0;
    if (st->blend) {
        int cs = (st->blend_a == 0) - (st->blend_b == 0), ks = st->blend_d == 0;
        int cd = (st->blend_a == 1) - (st->blend_b == 1), kd = st->blend_d == 1;
        uint64_t sf = blend_factor(cs, ks, st->blend_c), df = blend_factor(cd, kd, st->blend_c);
        uint64_t eq = (cs < 0 && !ks) ? BGFX_STATE_BLEND_EQUATION_REVSUB : (cd < 0 && !kd) ? BGFX_STATE_BLEND_EQUATION_SUB : BGFX_STATE_BLEND_EQUATION_ADD;
        state |= BGFX_STATE_BLEND_FUNC_SEPARATE(sf, df, BGFX_STATE_BLEND_ONE, BGFX_STATE_BLEND_ZERO) | BGFX_STATE_BLEND_EQUATION_SEPARATE(eq, BGFX_STATE_BLEND_EQUATION_ADD);
        if (st->blend_c == 2) { uint32_t f = (uint32_t)fminf(255.f, st->blend_fix * 255.f / 128.f); rgba_factor = f << 24 | f << 16 | f << 8 | f; }
    }
    bgfx::setState(state, rgba_factor);
    int x0 = (int)floorf(st->sx0 * scale), y0 = (int)floorf(st->sy0 * scale);
    int x1 = (int)ceilf((st->sx1 + 1) * scale), y1 = (int)ceilf((st->sy1 + 1) * scale);
    if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0; if (x1 > W) x1 = W; if (y1 > H) y1 = H;
    if (x1 <= x0 || y1 <= y0) return;
    bgfx::setScissor((uint16_t)x0, (uint16_t)y0, (uint16_t)(x1 - x0), (uint16_t)(y1 - y0));
    float vi[4] = { 1.0f / vw, 1.0f / vh, 0, 0 };
    bool has = st->texture && st->texture < texs.size() && bgfx::isValid(texs[st->texture]);
    float f0[4] = { has ? 1.f : 0.f, (float)st->tfx, (float)st->tcc, (float)st->atst };
    float f1[4] = { (float)st->aref, (float)st->afail, (float)st->perspective, b->prim == PORT_HAL_SPRITES ? 1.f : 0.f };
    float f2[4] = { has ? (float)tw[st->texture] : 1.f, has ? (float)th[st->texture] : 1.f, st->linear ? 1.f : 0.f, 0 };
    bgfx::setUniform(u_vinfo, vi); bgfx::setUniform(u_f0, f0); bgfx::setUniform(u_f1, f1); bgfx::setUniform(u_f2, f2);
    uint32_t flags = (st->linear ? 0 : (BGFX_SAMPLER_MIN_POINT | BGFX_SAMPLER_MAG_POINT)) | (st->clamp_u ? BGFX_SAMPLER_U_CLAMP : 0) | (st->clamp_v ? BGFX_SAMPLER_V_CLAMP : 0);
    bgfx::setTexture(0, s_tex, has ? texs[st->texture] : dummy, flags);
    bgfx::setVertexBuffer(0, &tvb);
    bgfx::submit(view, prog);
}

void end_frame(uint32_t *out, int *ow, int *oh) {
    if (out) {
        bgfx::TextureRegion dst, src;
        dst.init(rb); src.init(rt);
        bgfx::blit(1, dst, src);
        bgfx::TextureRegion rr; rr.init(rb);
        uint32_t ready = bgfx::read(rr, readbuf.data());
        uint32_t f = bgfx::frame();
        while (f < ready) f = bgfx::frame();
        for (size_t i = 0; i < readbuf.size(); i++) {
            uint32_t p = readbuf[i];
            uint32_t a = (uint32_t)lroundf((p >> 24) * 128.0f / 255.0f);
            out[i] = (p & 0xFFFFFFu) | a << 24;
        }
        if (ow) *ow = W;
        if (oh) *oh = H;
    } else {
        bgfx::frame();
    }
}

const PortHalGpu gpu = { "bgfx", create, destroy, driver, tex_create, tex_update, tex_destroy, begin_frame, draw, end_frame };
}  // namespace

extern "C" const PortHalGpu *port_hal_gpu_bgfx(void) { return &gpu; }
#endif
