// P104 GS GPU backend, step 1: 1x shadow renderer on the SDL3 GPU (see gs_gpu.h).
#include "gs_gpu.h"
#include "texpack.h"
#include <sys/resource.h>
#include "gs_raster.h"
#include "override_abi.h"
#include "runtime/gs/ps2_gs_common.h"
#include "stb_image_write.h"
#include "../include/port_gscap_hal.h"
#include <SDL3/SDL.h>
extern "C" void port_gfx_present_gpu(void *gpu_device, void *gpu_texture, int w, int h);
extern "C" int port_gfx_display_lines(void);   // P141: pixel lines of the window's display (host_render.c)
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace cvs2::recomp {
namespace {
using Clock = std::chrono::steady_clock;
double msSince(Clock::time_point t) { return std::chrono::duration<double, std::milli>(Clock::now() - t).count(); }

constexpr uint32_t kPageBytes = 8192u;
constexpr uint32_t kPages = 512u;
constexpr int kMaxW = 1024, kMaxH = 512;   // largest target compared (frame buffers here are 640 x 224..448)

uint64_t mix(uint64_t h, uint64_t v) { return (h ^ v) * 1099511628211ull; }

bool indexed(uint8_t psm) { return psm == GS_PSM_T8 || psm == GS_PSM_T4 || psm == GS_PSM_T8H || psm == GS_PSM_T4HL || psm == GS_PSM_T4HH; }

uint32_t toRgba(uint32_t psm, uint32_t p)
{
    if (psm == GS_PSM_CT16 || psm == GS_PSM_CT16S)
    {
        const uint32_t r = (p & 0x1Fu) << 3, g = ((p >> 5) & 0x1Fu) << 3, b = ((p >> 10) & 0x1Fu) << 3;
        return r | g << 8 | b << 16 | ((p & 0x8000u) ? 0x80000000u : 0u);
    }
    if (psm == GS_PSM_CT24)
        return (p & 0xFFFFFFu) | 0x80000000u;
    return p;
}

void readTarget(const GsRasterBackend &raster, uint32_t fbp, uint32_t fbw, uint32_t psm, uint32_t w, uint32_t h,
                std::vector<uint32_t> &out)
{
    out.resize(static_cast<size_t>(w) * h);
    const uint32_t base = GSInternal::framePageBaseToBlock(fbp);
    for (uint32_t y = 0; y < h; ++y)
        for (uint32_t x = 0; x < w; ++x)
            out[static_cast<size_t>(y) * w + x] = toRgba(psm, raster.ReadVram(psm, base, fbw, x, y));
}
}  // namespace

std::unique_ptr<GsGpuShadow> GsGpuShadow::create()
{
    const char *mode = std::getenv("CVS2_GS_GPU");
    if (!mode || !*mode || !std::strcmp(mode, "0") || !std::strcmp(mode, "off"))
        return nullptr;
    const bool presentMode = !std::strcmp(mode, "on");
    if (!presentMode && std::strcmp(mode, "compare") && std::strcmp(mode, "1"))
    {
        std::fprintf(stderr, "[gsgpu] CVS2_GS_GPU=%s: use 'compare' or 'on'; GPU off\n", mode);
        return nullptr;
    }
    std::unique_ptr<GsGpuShadow> g(new GsGpuShadow());
    g->m_present = presentMode;
    if (const char *e = std::getenv("CVS2_GS_CPU"))
        g->m_keepCpu = e[0] == '1';
    if (const char *e = std::getenv("CVS2_GS_SCALE"))
        g->m_scale = !std::strcmp(e, "fit") ? 0 : std::clamp(std::atoi(e), 1, 5);
    if (!presentMode)
        g->m_scale = 1;   // the compare reads the target back at 1x
    if (const char *e = std::getenv("CVS2_GS_TEXFILTER"); e && presentMode)   // P141 (compare mode stays exact)
        for (std::string item; *e; e += *e == ',')
        {
            const char *q = std::strchr(e, ',');
            item.assign(e, q ? q : e + std::strlen(e));
            e += item.size();
            const size_t eq = item.find('=');
            const std::string cls = item.substr(0, eq), mode = eq == std::string::npos ? "" : item.substr(eq + 1);
            static const char *const names[] = {"native", "nearest", "bilinear", "scale2x", "scale4x"};
            int m = -1;
            for (int i = 0; i < 5; ++i)
                if (mode == names[i]) m = i;
            const int c = cls == "sprite" ? 0 : cls == "poly" ? 1 : -1;
            if (m < 0 || c < 0)
                std::fprintf(stderr, "[gsgpu] CVS2_GS_TEXFILTER: ignored '%s' (sprite|poly=native|nearest|bilinear|scale2x|scale4x)\n", item.c_str());
            else
                g->m_filter[c] = static_cast<uint8_t>(m);
        }
    if (presentMode)
        s_presenter = g.get();
    if (const char *e = std::getenv("CVS2_GS_GPU_LOG"))
        g->m_logEvery = std::max<uint64_t>(1, std::strtoull(e, nullptr, 0));
    g->m_dump = std::getenv("CVS2_GS_GPU_DUMP");
    if (const char *e = std::getenv("CVS2_GS_GPU_DUMP_OVER"))
        g->m_dumpOver = std::strtoull(e, nullptr, 0);
    if (const char *e = std::getenv("CVS2_GS_GPU_DUMP_FROM"))
        g->m_dumpFrom = std::strtoull(e, nullptr, 0);
    if (const char *e = std::getenv("CVS2_GS_GPU_DUMP_FLIPS"))
        for (const char *q = e; *q;)
        {
            char *end;
            g->m_dumpFlips.push_back(std::strtoull(q, &end, 0));
            q = *end ? end + 1 : end;
        }
    if (presentMode)
        std::fprintf(stderr, "[gsgpu] GS GPU backend: present mode (GPU frame presented at %s; %s)\n",
                     g->m_scale ? (std::to_string(g->m_scale) + "x").c_str() : "fit",
                     g->m_keepCpu ? "the CPU raster still draws (CVS2_GS_CPU=1)" : "the CPU raster does not draw");
    if (presentMode && (g->m_filter[0] || g->m_filter[1]))
    {
        static const char *const names[] = {"native", "nearest", "bilinear", "scale2x", "scale4x"};
        std::fprintf(stderr, "[gsgpu] texture filter: sprite %s, poly %s\n", names[g->m_filter[0]], names[g->m_filter[1]]);
    }
    else
        std::fprintf(stderr, "[gsgpu] GS GPU backend: compare mode (CPU raster presents; GPU frames are drawn and compared)\n");
    return g;
}

GsGpuShadow *GsGpuShadow::s_presenter = nullptr;

bool GsGpuShadow::presentGpu(uint32_t fbp, int parity, int mode)
{
    if (!m_ready || !m_fieldW)
        return false;
    const auto it = std::find(m_slotFbp.begin(), m_slotFbp.end(), fbp);
    if (it == m_slotFbp.end())
        return false;   // a buffer the GPU never drew (boot, image transfers): the CPU frame is presented
    int w = 0, h = 0;
    void *tex = port_hal_sdl3_weave(static_cast<int>(it - m_slotFbp.begin()), static_cast<int>(m_fieldW), static_cast<int>(m_fieldH),
                                    parity, mode, &w, &h);
    if (!tex)
        return false;
    port_gfx_present_gpu(port_hal_sdl3_device(), tex, w, h);
    const uint64_t flip = flip_count();
    if (m_dump && std::find(m_dumpFlips.begin(), m_dumpFlips.end(), flip) != m_dumpFlips.end())
    {
        std::vector<uint32_t> px(static_cast<size_t>(w) * h);
        if (port_hal_sdl3_download(tex, w, h, px.data()))
        {
            for (auto &p : px) p |= 0xFF000000u;
            const std::string name = std::string(m_dump) + "_" + std::to_string(flip) + "_gpu" + std::to_string(m_scale) + "x.png";
            stbi_write_png(name.c_str(), w, h, 4, px.data(), w * 4);
            std::fprintf(stderr, "[gsgpu] flip %llu: presented %dx%d (scale %d, parity %d, mode %d) -> %s\n",
                         (unsigned long long)flip, w, h, m_scale, parity, mode, name.c_str());
        }
    }
    return true;
}

bool gs_gpu_cpu_draws()
{
    return !GsGpuShadow::s_presenter || GsGpuShadow::s_presenter->cpuDraws();
}

bool gs_gpu_present(uint32_t fbp, int parity, int mode)
{
    return GsGpuShadow::s_presenter && GsGpuShadow::s_presenter->presentGpu(fbp, parity, mode);
}

GsGpuShadow::~GsGpuShadow()
{
    if (s_presenter == this)
        s_presenter = nullptr;
    if (m_ready)
        port_hal_gpu_sdl3()->destroy();
}

void GsGpuShadow::noteTransfer(uint32_t direction, uint32_t srcBegin, uint32_t srcEnd, uint32_t dstBegin, uint32_t dstEnd,
                               uint32_t bytes)
{
    auto rendered = [&](uint32_t b, uint32_t e) {
        if (e <= b) return false;
        for (uint32_t p = b / kPageBytes; p <= std::min<uint32_t>((e - 1u) / kPageBytes, kPages - 1u); ++p)
            if (m_pageOwner[p]) return true;
        return false;
    };
    m_inv.xfer[std::min<uint32_t>(direction, 2u)]++;
    if (direction == 1u)
    {
        m_inv.l2hBytes += bytes;
        m_inv.l2hRendered += rendered(srcBegin, srcEnd);
    }
    else
    {
        if (direction == 2u)
            m_inv.l2lRendered += rendered(srcBegin, srcEnd);
        if (rendered(dstBegin, dstEnd))
            ++m_inv.uploadsOverRendered;
        if (dstEnd > dstBegin)
            for (uint32_t p = dstBegin / kPageBytes; p <= std::min<uint32_t>((dstEnd - 1u) / kPageBytes, kPages - 1u); ++p)
                m_pageOwner[p] = 0;
    }
}

void GsGpuShadow::touch(uint32_t begin, uint32_t end)
{
    if (end <= begin)
        return;
    ++m_gen;
    const uint32_t last = std::min<uint32_t>((end - 1u) / kPageBytes, kPages - 1u);
    for (uint32_t p = begin / kPageBytes; p <= last; ++p)
        m_pageGen[p] = m_gen;
}

bool GsGpuShadow::fresh(const Tex &t) const
{
    for (uint32_t p = t.firstPage; p <= t.lastPage; ++p)
        if (m_pageGen[p] > t.gen)
            return false;
    return true;
}

namespace
{
// P141: Scale2x (AdvMAME2x) of a w x h RGBA image; edges repeat the border texel. Outputs only input values.
void scale2x(const std::vector<uint32_t> &in, int w, int h, std::vector<uint32_t> &out)
{
    out.resize(static_cast<size_t>(w) * h * 4);
    const int ow = w * 2;
    for (int y = 0; y < h; ++y)
    {
        const uint32_t *r = &in[static_cast<size_t>(y) * w];
        const uint32_t *up = &in[static_cast<size_t>(y > 0 ? y - 1 : y) * w];
        const uint32_t *dn = &in[static_cast<size_t>(y + 1 < h ? y + 1 : y) * w];
        uint32_t *o0 = &out[static_cast<size_t>(2 * y) * ow], *o1 = o0 + ow;
        for (int x = 0; x < w; ++x)
        {
            const uint32_t p = r[x], a = up[x], d = dn[x], c = r[x > 0 ? x - 1 : x], b = r[x + 1 < w ? x + 1 : x];
            uint32_t e0 = p, e1 = p, e2 = p, e3 = p;
            if (a != d && c != b)
            {
                if (c == a) e0 = a;
                if (a == b) e1 = b;
                if (c == d) e2 = c;
                if (b == d) e3 = d;
            }
            o0[2 * x] = e0; o0[2 * x + 1] = e1; o1[2 * x] = e2; o1[2 * x + 1] = e3;
        }
    }
}
constexpr size_t kMaxUpscaledTexels = 2048u * 2048u;   // 16 MiB a texture; larger ones get fewer passes
}

std::shared_ptr<GsGpuShadow::Tex> GsGpuShadow::texture(const GSDrawState &st, const GsRasterBackend &raster,
                                                       const uint16_t *clut, int k)
{
    const GSTex0Reg &t0 = st.context.tex0;
    uint64_t key = 1469598103934665603ull;
    key = mix(key, t0.tbp0); key = mix(key, t0.tbw); key = mix(key, t0.psm);
    key = mix(key, st.textureWidth); key = mix(key, st.textureHeight);
    key = mix(key, st.texa.ta0 | st.texa.ta1 << 8 | (st.texa.aem ? 1u << 16 : 0u));
    if (k > 1)
        key = mix(key, 0x5C41E000u | static_cast<uint32_t>(k));   // P141: the upscaled copy is its own entry
    if (indexed(t0.psm))
    {
        const uint16_t *c = clut ? clut : raster.clut().data();
        key = mix(key, t0.cpsm | t0.csm << 8 | t0.csa << 16);
        for (int i = 0; i < 512; i += 4)
        {
            uint64_t w;
            std::memcpy(&w, c + i, 8);
            key = mix(key, w);
        }
    }
    static const bool nocache = std::getenv("CVS2_GS_GPU_NOCACHE") != nullptr;
    auto it = m_cache.find(key);
    if (it != m_cache.end() && fresh(*it->second) && !nocache)
        return it->second;
    const auto t0time = Clock::now();
    auto tex = std::make_shared<Tex>();
    tex->w = std::max<int>(1, st.textureWidth);
    tex->h = std::max<int>(1, st.textureHeight);
    raster.decodeTexture(st, clut, tex->px);
    if (k > 1)
    {
        const auto u0 = Clock::now();
        std::vector<uint32_t> tmp;
        while (tex->k < k && static_cast<size_t>(tex->w * tex->k * 2) * (tex->h * tex->k * 2) <= kMaxUpscaledTexels)
        {
            scale2x(tex->px, tex->w * tex->k, tex->h * tex->k, tmp);
            tex->px.swap(tmp);
            tex->k *= 2;
        }
        if (tex->k > 1)
            ++m_stats.texUpscaled;
        m_stats.upscaleMs += msSince(u0);
    }
    if (TexturePack *pack = m_present ? active_texture_pack() : nullptr; pack && pack->has_index())
        applyPack(*pack, st, raster, clut, *tex);
    uint32_t b = 0, e = 0;
    GsRasterBackend::textureBytes(st, b, e);
    tex->firstPage = std::min(b / kPageBytes, kPages - 1u);
    tex->lastPage = std::min(e ? (e - 1u) / kPageBytes : 0u, kPages - 1u);
    tex->gen = m_gen;
    if (it != m_cache.end())
        it->second = tex;   // the old entry's GPU handle is released by present() once nothing uses it
    else
        m_cache.emplace(key, tex);
    ++m_stats.texDecoded;
    m_stats.decodeMs += msSince(t0time);
    return tex;
}

// P144: find the pack's tiles in this texture's palette indices (a TIM2 picture at the origin, sprite chars in square
// slots of T4 pages) and draw their N x images over an N x copy of the texture. Indexed images take the draw's CLUT,
// so palette swaps stay live; RGBA images convert alpha back to the GS range (exports wrote min(255, 2a)).
void GsGpuShadow::applyPack(TexturePack &pack, const GSDrawState &st, const GsRasterBackend &raster, const uint16_t *clut, Tex &tex)
{
    const auto t0 = Clock::now();
    std::vector<uint8_t> idx;
    if (!raster.decodeIndices(st, idx))
        return;
    const int tw = tex.w, th = tex.h;
    if (static const char *dbg = std::getenv("CVS2_TEXPACK_DEBUG"); dbg)   // P144: raw index pages for offline study
    {
        static int dumped = 0;
        if (dumped < 400)
        {
            char path[1024];
            std::snprintf(path, sizeof path, "%s/idx_%03d_psm%u_%dx%d.bin", dbg, dumped++, st.context.tex0.psm, tw, th);
            if (FILE *f = std::fopen(path, "wb")) { std::fwrite(idx.data(), 1, idx.size(), f); std::fclose(f); }
        }
    }
    struct Hit { const TexturePack::Tile *t; int dx, dy; };
    std::vector<Hit> hits;
    for (const auto &[w, h] : pack.origin_sizes())
        if (w <= tw && h <= th && 2 * w > tw && 2 * h > th)
            if (const TexturePack::Tile *t = pack.tile(TexturePack::tile_hash(idx.data(), tw, w, h)); t && t->w == w && t->h == h)
                hits.push_back({t, 0, 0});
    const uint8_t psm = st.context.tex0.psm;
    if (hits.empty() && (psm == GS_PSM_T4 || psm == GS_PSM_T4HL || psm == GS_PSM_T4HH) && !pack.block_sizes().empty())
    {
        std::vector<uint8_t> covered(static_cast<size_t>(tw) * th, 0);
        const auto &sizes = pack.block_sizes();
        for (auto s = sizes.rbegin(); s != sizes.rend(); ++s)
            for (int by = 0; by + *s <= th; by += *s)
                for (int bx = 0; bx + *s <= tw; bx += *s)
                {
                    if (covered[static_cast<size_t>(by) * tw + bx])
                        continue;
                    const TexturePack::Tile *t = pack.tile(TexturePack::tile_hash(&idx[static_cast<size_t>(by) * tw + bx], tw, *s, *s));
                    if (!t || t->w != *s || t->h != *s)
                        continue;
                    hits.push_back({t, bx, by});
                    for (int y = by; y < by + *s; ++y)
                        std::memset(&covered[static_cast<size_t>(y) * tw + bx], 1, static_cast<size_t>(*s));
                }
    }
    if (static const char *dbg = std::getenv("CVS2_TEXPACK_DEBUG"); dbg)
    {
        static int lines = 0;
        if (lines++ < 600)
            std::fprintf(stderr, "[texpack-dbg] psm %u %dx%d tbp %u csa %u: %zu hits, k %d\n", psm, tw, th, st.context.tex0.tbp0,
                         st.context.tex0.csa, hits.size(), tex.k);
    }
    if (hits.empty())
    {
        m_stats.packMs += msSince(t0);
        return;
    }
    const int n = pack.scale();
    // the base: the texture at n x (the class filter's Scale2x passes when it asked for them, then nearest)
    if (tex.k < n)
    {
        const int f = n / tex.k, sw = tex.w * tex.k, sh = tex.h * tex.k;
        std::vector<uint32_t> big(static_cast<size_t>(sw) * f * sh * f);
        for (int y = 0; y < sh * f; ++y)
            for (int x = 0; x < sw * f; ++x)
                big[static_cast<size_t>(y) * sw * f + x] = tex.px[static_cast<size_t>(y / f) * sw + x / f];
        tex.px.swap(big);
        tex.k = n;
    }
    else if (tex.k > n)
        return;   // a larger filter upscale than the pack: keep it (not expected: packs are 4x, Scale4x is the largest)
    uint32_t pal[256];
    bool palReady = false;
    const int W = tex.w * n;
    for (const Hit &h : hits)
    {
        std::shared_ptr<const PngImage> img = pack.image(h.t->key);
        if (!img)
        {
            ++m_stats.packFallbacks;
            continue;
        }
        if (img->indexed && !palReady)
        {
            for (int i = 0; i < 256; ++i)
                pal[i] = raster.clutColour(st, clut ? clut : raster.clut().data(), static_cast<uint8_t>(i));
            palReady = true;
        }
        const int sx = h.t->x * n, sy = h.t->y * n, w = std::min(h.t->w * n, img->w - sx), hh = std::min(h.t->h * n, img->h - sy);
        for (int y = 0; y < hh && h.dy * n + y < tex.h * n; ++y)
        {
            uint32_t *dst = &tex.px[static_cast<size_t>(h.dy * n + y) * W + h.dx * n];
            const size_t so = static_cast<size_t>(sy + y) * img->w + sx;
            const int ww = std::min(w, W - h.dx * n);
            if (img->indexed)
                for (int x = 0; x < ww; ++x) dst[x] = pal[img->idx[so + x]];
            else
                for (int x = 0; x < ww; ++x)
                {
                    const uint32_t c = img->rgba[so + x];
                    dst[x] = (c & 0x00FFFFFFu) | (((c >> 24) + 1u) / 2u) << 24;
                }
        }
        ++m_stats.packTiles;
    }
    ++m_stats.packTextures;
    m_stats.packMs += msSince(t0);
}

GsGpuShadow::Target &GsGpuShadow::target(const GSDrawState &st, const GsRasterBackend &raster)
{
    const GSFrameReg &f = st.context.frame;
    for (Target &t : m_targets)
        if (t.fbp == f.fbp && t.fbw == f.fbw && t.psm == f.psm)
            return t;
    Target t;
    t.fbp = f.fbp;
    t.fbw = std::max<uint32_t>(f.fbw, 1u);
    t.psm = f.psm;
    t.w = std::min<uint32_t>(t.fbw * 64u, kMaxW);
    t.h = std::min<uint32_t>(static_cast<uint32_t>(st.context.scissor.y1) + 1u, kMaxH);
    if (cpuDraws())   // P143: without CPU drawing VRAM holds no frame to start from
        readTarget(raster, t.fbp, t.fbw, t.psm, t.w, t.h, t.base);
    m_targets.push_back(std::move(t));
    return m_targets.back();
}

void GsGpuShadow::record(const GSPrimitiveBatch &batch, const GsRasterBackend &raster, const uint16_t *clut)
{
    if (batch.vertexCount == 0u)
        return;
    const GSDrawState &st = batch.state;
    const uint8_t prim = static_cast<uint8_t>(st.prim.type);
    if (prim < 3u || prim > 6u)
        ++m_points;
    else
    {
        Target &t = target(st, raster);
        Draw d{};
        GsRasterBackend::fillCapDraw(batch, d.d);
        d.fogcol = st.fogR | static_cast<uint32_t>(st.fogG) << 8 | static_cast<uint32_t>(st.fogB) << 16;
        // the target can grow when a later draw's scissor reaches lower rows
        if (static_cast<uint32_t>(st.context.scissor.y1) + 1u > t.h && t.h < static_cast<uint32_t>(kMaxH))
        {
            t.h = std::min<uint32_t>(static_cast<uint32_t>(st.context.scissor.y1) + 1u, kMaxH);
            if (t.draws.empty() && cpuDraws())
                readTarget(raster, t.fbp, t.fbw, t.psm, t.w, t.h, t.base);
        }
        if (st.prim.tme)
        {
            uint32_t sb = 0, se = 0;
            GsRasterBackend::textureBytes(st, sb, se);
            for (uint32_t p = sb / kPageBytes; se > sb && p <= std::min<uint32_t>((se - 1u) / kPageBytes, kPages - 1u); ++p)
                if (m_pageOwner[p])
                {
                    ++m_inv.rtt[m_pageOwner[p]];
                    break;
                }
            // P141 class: 2D = GS sprites, UV-addressed (PRIM FST) triangles and STQ triangles with one q on all
            // three vertices (no perspective: the fighters are STQ triangle strips at constant q); 3D = the rest
            const int cls = prim == 6u || st.prim.fst || (d.d.v[0].q == d.d.v[1].q && d.d.v[1].q == d.d.v[2].q) ? 0 : 1;
            d.filter = m_filter[cls];
            d.tex = texture(st, raster, clut, d.filter == kScale4 ? 4 : d.filter == kScale2 ? 2 : 1);
            ++m_stats.classDraws[cls];
            m_stats.classScaled[cls] += d.tex->k > 1;
            m_stats.maxTexW = std::max<uint64_t>(m_stats.maxTexW, d.tex->w);
            m_stats.maxTexH = std::max<uint64_t>(m_stats.maxTexH, d.tex->h);
            uint32_t tb = 0, te = 0, fb = 0, fe = 0;
            GsRasterBackend::textureBytes(st, tb, te);
            GsRasterBackend::targetBytes(st, false, fb, fe);
            if (tb < fe && fb < te)
                ++t.feedback;
        }
        t.draws.push_back(std::move(d));
    }
    // what this draw writes: later textures over those pages must be decoded again
    const GSFrameReg &fr = st.context.frame;
    const bool zw = (st.context.test & 0x10000u) && !st.context.zbuf.zmask;
    ++m_inv.targets[fr.fbp | std::min<uint32_t>(fr.fbw, 63u) << 10 | static_cast<uint32_t>(fr.psm) << 16];
    if (zw)
        ++m_inv.targets[st.context.zbuf.zbp | static_cast<uint32_t>(st.context.zbuf.psm) << 16 | 1u << 31];
    auto own = [&](uint32_t b, uint32_t e, uint32_t key) {
        for (uint32_t p = b / kPageBytes; e > b && p <= std::min<uint32_t>((e - 1u) / kPageBytes, kPages - 1u); ++p)
            m_pageOwner[p] = key;
    };
    uint32_t b = 0, e = 0;
    GsRasterBackend::targetBytes(st, false, b, e);
    touch(b, e);
    if (fr.fbmsk != 0xFFFFFFFFu)
        own(b, e, (fr.fbp | static_cast<uint32_t>(fr.psm) << 16) | 0x40000000u);
    if (zw)
    {
        GsRasterBackend::targetBytes(st, true, b, e);
        touch(b, e);
        own(b, e, st.context.zbuf.zbp | static_cast<uint32_t>(st.context.zbuf.psm) << 16 | 1u << 31);
    }
}

void GsGpuShadow::present(const GsRasterBackend &raster)
{
    const uint64_t flip = flip_count();
    ++m_frame;
    std::vector<Target> targets;
    targets.swap(m_targets);
    const uint32_t points = m_points;
    m_points = 0;
    if (targets.empty())
        return;
    ++m_stats.frames;
    m_stats.points += points;
    size_t main = 0;
    for (size_t i = 0; i < targets.size(); ++i)
    {
        m_stats.draws += targets[i].draws.size();
        if (targets[i].draws.size() > targets[main].draws.size())
            main = i;
    }
    Target &t = targets[main];
    for (size_t i = 0; i < targets.size(); ++i)
        if (i != main)
            m_stats.offscreenDraws += targets[i].draws.size();
    m_stats.feedbackDraws += t.feedback;

    const PortHalGpu *gpu = port_hal_gpu_sdl3();
    if (!m_ready && !m_failed)
    {
        if (!m_scale)   // fit (P141, user): the smallest whole multiple of 448 lines covering the window's display,
        {               // shown shrunk to fit (3x on 1080 lines, 5x on 2160); P143 took the largest that fits
            const int lines = port_gfx_display_lines();
            m_scale = std::clamp(lines > 0 ? (lines + 447) / 448 : 1, 1, 5);
            std::fprintf(stderr, "[gsgpu] render scale fit: %dx (display %d lines)\n", m_scale, lines);
        }
        // P143: from 2x the fields are drawn at N x 2N, so each covers the whole progressive frame
        PortHalTargetDesc desc{kMaxW, kMaxH, static_cast<float>(m_scale), static_cast<float>(m_scale >= 2 ? 2 * m_scale : m_scale), true, "CVS2 GS GPU"};
        m_ready = gpu && gpu->create(&desc);
        m_failed = !m_ready;
        std::fprintf(stderr, "[gsgpu] SDL3 GPU %s (%s)\n", m_ready ? "ready" : "failed: CPU raster only",
                     m_ready ? gpu->driver() : "");
    }
    // drop cache entries unused for 120 frames, then release the GPU handle of every texture nothing uses any more
    for (auto it = m_cache.begin(); it != m_cache.end();)
        if (it->second->lastFrame && m_frame - it->second->lastFrame > 120)
            it = m_cache.erase(it);
        else
            ++it;
    for (auto &l : m_live)
        if (l.use_count() == 1)
        {
            if (m_ready) gpu->texture_destroy(l->handle);
            l->handle = 0;
        }
    m_live.erase(std::remove_if(m_live.begin(), m_live.end(), [](const std::shared_ptr<Tex> &l) { return l->handle == 0; }), m_live.end());
    if (!m_ready)
    {
        ++m_stats.skipped;
        return;
    }

    const auto g0 = Clock::now();
    for (Draw &d : t.draws)
        if (d.tex)
        {
            d.tex->lastFrame = m_frame;
            if (!d.tex->handle)
            {
                d.tex->handle = gpu->texture_create(d.tex->w * d.tex->k, d.tex->h * d.tex->k, d.tex->px.data());
                if (d.tex->handle)
                    m_live.push_back(d.tex);
                else
                {
                    static int warned = 0;
                    if (warned++ < 5)
                        std::fprintf(stderr, "[gsgpu] flip %llu: texture_create %dx%d failed (%zu cached, %zu live)\n",
                                     (unsigned long long)flip, d.tex->w, d.tex->h, m_cache.size(), m_live.size());
                }
            }
        }
    gpu->begin_frame(true, 0);
    port_hal_submit_begin(gpu);
    uint32_t baseHandle = 0;
    if (cpuDraws())   // the target's VRAM content before the first draw; without CPU drawing VRAM holds no frame
    {
        baseHandle = gpu->texture_create(static_cast<int>(t.w), static_cast<int>(t.h), t.base.data());
        {
            // target contents before the first draw (image transfers, the previous field): one opaque sprite
            PortHalState st;
            std::memset(&st, 0, sizeof st);
            st.rules = 1; st.texture = baseHandle; st.tfx = 1; st.tcc = 1; st.clamp_u = st.clamp_v = 1;
            st.atst = PORT_HAL_ATST_ALWAYS; st.ztst = PORT_HAL_Z_ALWAYS;
            st.sx0 = 0; st.sy0 = 0; st.sx1 = static_cast<int16_t>(t.w - 1); st.sy1 = static_cast<int16_t>(t.h - 1);
            PortHalVertex v[2];
            std::memset(v, 0, sizeof v);
            v[1].x = static_cast<float>(t.w); v[1].y = static_cast<float>(t.h); v[1].u = 1; v[1].v = 1; v[0].q = v[1].q = 1;
            v[1].r = v[1].g = v[1].b = v[1].a = 0x80;
            port_hal_submit(PORT_HAL_SPRITES, &st, v, 2);
        }
    }
    for (const Draw &d : t.draws)
    {
        PortHalState st;
        PortHalVertex v[3];
        PortHalPrim pr;
        const uint32_t n = port_gscap_to_hal(&d.d, d.tex ? d.tex->handle : 0, d.fogcol, &st, v, &pr);
        if (d.tex && d.filter)   // P141 texture filter for this draw's class
        {
            if (d.filter == kNearest || d.tex->k > 1) st.linear = 0;
            else if (d.filter == kBilinear) st.linear = 1;
            st.tex_scale = static_cast<uint8_t>(d.tex->k);
        }
        if (n)
            port_hal_submit(pr, &st, v, n);
    }
    port_hal_submit_end();
    int ow = 0, oh = 0;
    if (!m_present)
        m_out.resize(static_cast<size_t>(kMaxW) * kMaxH);
    gpu->end_frame(m_present ? nullptr : m_out.data(), &ow, &oh);   // P143: present mode keeps the frame on the GPU
    if (baseHandle)
        gpu->texture_destroy(baseHandle);
    const double gms = msSince(g0);
    m_stats.gpuMs += gms;
    m_stats.worstGpuMs = std::max(m_stats.worstGpuMs, gms);
    m_fieldW = t.w;
    m_fieldH = t.h;
    if (m_present)   // keep this frame buffer's field on the GPU; the presenter weaves the displayed one
    {
        auto it = std::find(m_slotFbp.begin(), m_slotFbp.end(), t.fbp);
        size_t slot = it != m_slotFbp.end() ? static_cast<size_t>(it - m_slotFbp.begin()) : m_slotFbp.size();
        if (slot == m_slotFbp.size())
        {
            if (m_slotFbp.size() < 4) m_slotFbp.push_back(t.fbp);
            else { slot = m_nextSlot; m_nextSlot = (m_nextSlot + 1) % 4; m_slotFbp[slot] = t.fbp; }
        }
        port_hal_sdl3_store(static_cast<int>(slot), static_cast<int>(t.w), static_cast<int>(t.h));
    }
    if (!m_present)
        compare(raster, t, flip, ow, oh);
    log(flip);
}

void GsGpuShadow::compare(const GsRasterBackend &raster, const Target &t, uint64_t flip, int ow, int oh)
{
    std::vector<uint32_t> cpu;
    readTarget(raster, t.fbp, t.fbw, t.psm, t.w, t.h, cpu);
    uint64_t diff = 0, big = 0;
    uint32_t worst = 0;
    std::vector<uint32_t> dimg;
    bool dump = m_dump && std::find(m_dumpFlips.begin(), m_dumpFlips.end(), flip) != m_dumpFlips.end();
    if (dump || (m_dump && m_dumpOver && m_dumpOverLeft > 0))
        dimg.assign(cpu.size(), 0);
    for (uint32_t y = 0; y < t.h && static_cast<int>(y) < oh; ++y)
        for (uint32_t x = 0; x < t.w && static_cast<int>(x) < ow; ++x)
        {
            const uint32_t g = m_out[static_cast<size_t>(y) * ow + x], c = cpu[static_cast<size_t>(y) * t.w + x];
            uint32_t dd = 0;
            for (int ch = 0; ch < 24; ch += 8)
                dd = std::max<uint32_t>(dd, static_cast<uint32_t>(std::abs(static_cast<int>((g >> ch) & 0xFFu) - static_cast<int>((c >> ch) & 0xFFu))));
            diff += dd != 0;
            big += dd > 8;
            worst = std::max(worst, dd);
            if (!dimg.empty())
                dimg[static_cast<size_t>(y) * t.w + x] = dd ? (0xFF000000u | (dd > 8 ? 0xFFu : 0x60u) | (dd > 8 ? 0u : 0x6000u))
                                                            : (0xFF000000u | ((c >> 2) & 0x3F3F3Fu));
        }
    if (!dump && m_dump && m_dumpOver && m_dumpOverLeft > 0 && big > m_dumpOver && flip >= m_dumpFrom)
    {
        dump = true;
        --m_dumpOverLeft;
    }
    ++m_stats.compared;
    m_stats.diffPx += diff;
    m_stats.bigPx += big;
    m_stats.worstBigPx = std::max<uint64_t>(m_stats.worstBigPx, big);
    m_stats.worstDelta = std::max<uint64_t>(m_stats.worstDelta, worst);
    m_stats.exactFrames += diff == 0;
    if (dump)
    {
        std::vector<uint32_t> gimg(cpu.size());
        for (uint32_t y = 0; y < t.h; ++y)
            for (uint32_t x = 0; x < t.w; ++x)
                gimg[static_cast<size_t>(y) * t.w + x] = (static_cast<int>(y) < oh && static_cast<int>(x) < ow ? m_out[static_cast<size_t>(y) * ow + x] : 0u) | 0xFF000000u;
        for (auto &p : cpu) p |= 0xFF000000u;
        const std::string pre = std::string(m_dump) + "_" + std::to_string(flip);
        stbi_write_png((pre + "_gpu.png").c_str(), int(t.w), int(t.h), 4, gimg.data(), int(t.w) * 4);
        stbi_write_png((pre + "_cpu.png").c_str(), int(t.w), int(t.h), 4, cpu.data(), int(t.w) * 4);
        stbi_write_png((pre + "_diff.png").c_str(), int(t.w), int(t.h), 4, dimg.data(), int(t.w) * 4);
        if (FILE *df = std::fopen((pre + "_draws.txt").c_str(), "w"))
        {
            for (size_t k = 0; k < t.draws.size(); ++k)
            {
                const PortGsCapDraw &d = t.draws[k].d;
                std::fprintf(df, "%zu prim %u flags %02x tfx %u tex %dx%d zbp %u zpsm %u zmsk %u test %llx alpha %llx sc %u,%u-%u,%u",
                             k, d.prim, d.flags, d.tfx, t.draws[k].tex ? t.draws[k].tex->w : 0, t.draws[k].tex ? t.draws[k].tex->h : 0,
                             d.zbp, d.zpsm, d.zmsk, (unsigned long long)d.test, (unsigned long long)d.alpha, d.sx0, d.sy0, d.sx1, d.sy1);
                for (int vi = 0; vi < 3 && vi < d.nvtx; ++vi)
                    std::fprintf(df, " | %.1f,%.1f z %.0f c %u,%u,%u,%u stq %.6g,%.6g,%.6g uv %.4g,%.4g", d.v[vi].x, d.v[vi].y, d.v[vi].z, d.v[vi].r, d.v[vi].g, d.v[vi].b, d.v[vi].a,
                                 d.v[vi].s, d.v[vi].t, d.v[vi].q, d.v[vi].u, d.v[vi].v);
                std::fputc('\n', df);
                if (k < 8 && t.draws[k].tex)
                {
                    std::vector<uint32_t> px = t.draws[k].tex->px;
                    for (auto &p : px) p = (p & 0xFFFFFFu) | 0xFF000000u;
                    stbi_write_png((pre + "_tex" + std::to_string(k) + ".png").c_str(), t.draws[k].tex->w, t.draws[k].tex->h, 4,
                                   px.data(), t.draws[k].tex->w * 4);
                    std::vector<uint32_t> al = t.draws[k].tex->px;
                    for (auto &p : al) { const uint32_t a = std::min<uint32_t>(255u, (p >> 24) * 2u); p = a | a << 8 | a << 16 | 0xFF000000u; }
                    stbi_write_png((pre + "_tex" + std::to_string(k) + "a.png").c_str(), t.draws[k].tex->w, t.draws[k].tex->h, 4,
                                   al.data(), t.draws[k].tex->w * 4);
                }
            }
            std::fclose(df);
        }
        std::fprintf(stderr, "[gsgpu] flip %llu: target fbp %u %ux%u, %zu draws, %llu px differ, %llu by >8, max %u -> %s_*.png\n",
                     (unsigned long long)flip, t.fbp, t.w, t.h, t.draws.size(), (unsigned long long)diff,
                     (unsigned long long)big, worst, pre.c_str());
    }
}

void GsGpuShadow::log(uint64_t flip)
{
    if (m_stats.frames % m_logEvery == 0)
    {
        const Stats &s = m_stats;
        const double n = static_cast<double>(std::max<uint64_t>(s.compared, 1));
        const double nf = static_cast<double>(std::max<uint64_t>(s.frames, 1));
        std::fprintf(stderr, "[gsgpu] flip %llu: %llu frames (%llu compared, %llu exact), draws %llu (off-screen %llu, "
                     "feedback %llu, points/lines %llu); RGB-different px/frame %.1f, >8 px/frame %.2f (worst frame %llu), "
                     "max delta %llu; textures decoded %llu (%.2f ms/frame), upscaled %llu (%.2f ms/frame); textured draws sprite %llu "
                     "(%llu upscaled), poly %llu (%llu upscaled), largest %llux%llu; pack textures %llu, tiles %llu, fallbacks %llu (%.2f ms/frame); GPU frame %.2f ms avg, %.2f worst (incl. readback)\n",
                     (unsigned long long)flip, (unsigned long long)s.frames, (unsigned long long)s.compared,
                     (unsigned long long)s.exactFrames, (unsigned long long)s.draws, (unsigned long long)s.offscreenDraws,
                     (unsigned long long)s.feedbackDraws, (unsigned long long)s.points, s.diffPx / n, s.bigPx / n,
                     (unsigned long long)s.worstBigPx, (unsigned long long)s.worstDelta, (unsigned long long)s.texDecoded,
                     s.decodeMs / nf, (unsigned long long)s.texUpscaled, s.upscaleMs / nf, (unsigned long long)s.classDraws[0], (unsigned long long)s.classScaled[0],
                     (unsigned long long)s.classDraws[1], (unsigned long long)s.classScaled[1], (unsigned long long)s.maxTexW,
                     (unsigned long long)s.maxTexH, (unsigned long long)s.packTextures, (unsigned long long)s.packTiles,
                     (unsigned long long)s.packFallbacks, s.packMs / nf, s.gpuMs / nf, s.worstGpuMs);
        m_stats = Stats{};
        // P142 inventory for the same window
        std::string tl, rl;
        std::vector<std::pair<uint32_t, uint64_t>> tv(m_inv.targets.begin(), m_inv.targets.end());
        std::sort(tv.begin(), tv.end(), [](auto &a, auto &b) { return a.second > b.second; });
        for (auto &[k, c] : tv)
            tl += (k >> 31 ? " Z" : " F") + std::to_string(k & 0x3FFu) + (k >> 31 ? "" : "/" + std::to_string((k >> 10) & 0x3Fu)) +
                  "/psm" + std::to_string((k >> 16) & 0x3Fu) + ":" + std::to_string(c);
        for (auto &[k, c] : m_inv.rtt)
            rl += (k >> 31 ? " Z" : " F") + std::to_string(k & 0x3FFu) + "/psm" + std::to_string((k >> 16) & 0x3Fu) + ":" + std::to_string(c);
        std::fprintf(stderr, "[gsgpu] inventory flip %llu: targets%s; render-to-texture draws%s; transfers h2l %llu, l2l %llu "
                     "(%llu from rendered), l2h %llu (%llu bytes, %llu from rendered), uploads over rendered %llu\n",
                     (unsigned long long)flip, tl.c_str(), rl.empty() ? " none" : rl.c_str(), (unsigned long long)m_inv.xfer[0],
                     (unsigned long long)m_inv.xfer[2], (unsigned long long)m_inv.l2lRendered, (unsigned long long)m_inv.xfer[1],
                     (unsigned long long)m_inv.l2hBytes, (unsigned long long)m_inv.l2hRendered, (unsigned long long)m_inv.uploadsOverRendered);
        if (const TexturePack *pack = m_present ? active_texture_pack() : nullptr)   // P144
        {
            struct rusage ru{};
            getrusage(RUSAGE_SELF, &ru);
#ifdef __APPLE__
            const double rssMiB = ru.ru_maxrss / 1048576.0;   // bytes on macOS
#else
            const double rssMiB = ru.ru_maxrss / 1024.0;      // KiB on Linux
#endif
            std::fprintf(stderr, "[texpack] flip %llu: %s; %llu images decoded (%.0f ms), cache %.0f MiB, process peak %.0f MiB\n",
                         (unsigned long long)flip, pack->summary().c_str(), (unsigned long long)pack->decode_count(), pack->decode_ms(),
                         pack->cache_bytes() / 1048576.0, rssMiB);
        }
        m_inv.targets.clear(); m_inv.rtt.clear();
        m_inv.xfer[0] = m_inv.xfer[1] = m_inv.xfer[2] = m_inv.l2hBytes = m_inv.l2hRendered = m_inv.l2lRendered = m_inv.uploadsOverRendered = 0;
    }
}
}  // namespace cvs2::recomp
