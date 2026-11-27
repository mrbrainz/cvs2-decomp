// P51: our own GS raster backend (see gs_raster.h). The pixel pipeline mirrors PS2Recomp's GSCpuBackend
// (ps2xRuntime/src/lib/gs/gs_cpu_backend.cpp, read only): same types, same expression order, same rounding,
// so output is bit-identical; only the texture page cache and the single-threaded loop are replaced.

#include "gs_raster.h"
#include "gs_gpu.h"

#include "runtime/gs/ps2_gs_common.h"
#include "runtime/gs/ps2_gs_memory.h"

#include "../include/port_gscap.h"
#include "override_abi.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <unordered_map>
#include <cfenv>
#include <cmath>
#include <cstdlib>

using namespace GSInternal;

namespace cvs2::recomp {
namespace {

using ReadFn = uint32_t (*)(uint8_t *, uint32_t, uint32_t, uint32_t, uint32_t);
using WriteFn = void (*)(uint8_t *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

struct VramFns
{
    std::array<ReadFn, 64> read{};
    std::array<WriteFn, 64> write{};
    VramFns()
    {
        using namespace GSMem;
        read.fill(ReadNull);
        write.fill(WriteNull);
        auto set = [&](uint32_t psm, ReadFn r, WriteFn w) { read[psm] = r; write[psm] = w; };
        set(GS_PSM_CT32, ReadCT32, WriteCT32);
        set(GS_PSM_CT24, ReadCT24, WriteCT24);
        set(GS_PSM_CT16, ReadCT16, WriteCT16);
        set(GS_PSM_CT16S, ReadCT16S, WriteCT16S);
        set(GS_PSM_T8, ReadP8, WriteP8);
        set(GS_PSM_T8H, ReadP8H, WriteP8H);
        set(GS_PSM_T4, ReadP4, WriteP4);
        set(GS_PSM_T4HH, ReadP4HH, WriteP4HH);
        set(GS_PSM_T4HL, ReadP4HL, WriteP4HL);
        set(GS_PSM_Z32, ReadZ32, WriteZ32);
        set(GS_PSM_Z24, ReadZ24, WriteZ24);
        set(GS_PSM_Z16, ReadZ16, WriteZ16);
        set(GS_PSM_Z16S, ReadZ16S, WriteZ16S);
    }
};
const VramFns &fns()
{
    static const VramFns table;
    return table;
}

float fabsQ(float q) { return (std::fabs(q) > 1.0e-8f) ? q : 1.0f; }

uint16_t rgba8888To5551(uint32_t c)
{
    uint32_t r = ((c >> 0) & 0xFF) >> 3;
    uint32_t g = ((c >> 8) & 0xFF) >> 3;
    uint32_t b = ((c >> 16) & 0xFF) >> 3;
    uint32_t a = ((c >> 24) & 0xFF) >> 7;
    return (r | (g << 5) | (b << 10) | (a << 15));
}

uint32_t rgba5551To8888(uint16_t c)
{
    uint32_t r = ((c >> 0) & 0x1F) << 3;
    uint32_t g = ((c >> 5) & 0x1F) << 3;
    uint32_t b = ((c >> 10) & 0x1F) << 3;
    uint32_t a = ((c >> 15) & 0x01) << 7;
    return (r | (g << 8) | (b << 16) | (a << 24));
}

uint32_t pack32(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    return static_cast<uint32_t>(r) | (g << 8) | (b << 16) | (a << 24);
}

uint32_t applyTexa(const GSTexaReg &texa, uint8_t psm, uint32_t texel)
{
    if (psm == GS_PSM_CT32)
        return texel;
    const uint8_t r = static_cast<uint8_t>(texel & 0xFFu);
    const uint8_t g = static_cast<uint8_t>((texel >> 8) & 0xFFu);
    const uint8_t b = static_cast<uint8_t>((texel >> 16) & 0xFFu);
    const bool rgbZero = r == 0u && g == 0u && b == 0u;
    uint8_t a = static_cast<uint8_t>((texel >> 24) & 0xFFu);
    switch (psm)
    {
    case GS_PSM_CT24:
        a = (texa.aem && rgbZero) ? 0u : texa.ta0;
        break;
    case GS_PSM_CT16:
    case GS_PSM_CT16S:
        if ((a & 0x80u) != 0u)
            a = texa.ta1;
        else
            a = (texa.aem && rgbZero) ? 0u : texa.ta0;
        break;
    default:
        break;
    }
    return (texel & 0x00FFFFFFu) | (static_cast<uint32_t>(a) << 24);
}

int wrapCoord(int coordinate, int textureSize, uint8_t mode, uint16_t regionMin, uint16_t regionMax)
{
    switch (mode & 0x3u)
    {
    case 0: return static_cast<int>(static_cast<uint32_t>(coordinate) & static_cast<uint32_t>(textureSize - 1));
    case 1: return clampInt(coordinate, 0, textureSize - 1);
    case 2: return std::min(std::max(coordinate, static_cast<int>(regionMin)), static_cast<int>(regionMax));
    case 3: return static_cast<int>((static_cast<uint32_t>(coordinate) & static_cast<uint32_t>(regionMin)) | static_cast<uint32_t>(regionMax));
    default: return coordinate;
    }
}

bool passesAlphaTest(uint64_t testReg, uint8_t alpha)
{
    if ((testReg & 0x1u) == 0u)
        return true;
    const uint8_t atst = static_cast<uint8_t>((testReg >> 1) & 0x7u);
    const uint8_t aref = static_cast<uint8_t>((testReg >> 4) & 0xFFu);
    switch (atst)
    {
    case 0: return false;
    case 1: return true;
    case 2: return alpha < aref;
    case 3: return alpha <= aref;
    case 4: return alpha == aref;
    case 5: return alpha >= aref;
    case 6: return alpha > aref;
    case 7: return alpha != aref;
    default: return true;
    }
}

struct WriteMask
{
    bool rgb = true, alpha = true, depth = true;
    bool framebuffer() const { return rgb || alpha; }
    bool anything() const { return framebuffer() || depth; }
};

WriteMask classifyAlphaTest(uint64_t testReg, uint8_t alpha, uint8_t framePsm)
{
    if (passesAlphaTest(testReg, alpha))
        return {};
    switch (static_cast<uint8_t>((testReg >> 12) & 0x3u))
    {
    case 1: return {true, true, false};   // FB_ONLY
    case 2: return {false, false, true};  // ZB_ONLY
    case 3:                               // RGB_ONLY (FB_ONLY unless RGBA32)
        if (framePsm == GS_PSM_CT32)
            return {true, false, false};
        return {true, true, false};
    default: return {false, false, false};  // KEEP
    }
}

bool passesDestinationAlphaTest(uint64_t testReg, uint8_t framePsm, uint32_t raw)
{
    if (((testReg >> 14) & 0x1u) == 0u)
        return true;
    const bool datm = ((testReg >> 15) & 0x1u) != 0u;
    switch (framePsm)
    {
    case GS_PSM_CT32: return (((raw >> 31) & 0x1u) != 0u) == datm;
    case GS_PSM_CT16:
    case GS_PSM_CT16S: return (((raw >> 15) & 0x1u) != 0u) == datm;
    default: return true;
    }
}

struct Combined { uint8_t r, g, b, a; };

Combined combineTexture(const GSTex0Reg &tex, uint8_t vr, uint8_t vg, uint8_t vb, uint8_t va,
                        uint8_t tr, uint8_t tg, uint8_t tb, uint8_t ta)
{
    const bool hasAlpha = tex.tcc != 0u;
    Combined out{tr, tg, tb, hasAlpha ? ta : va};
    switch (tex.tfx)
    {
    case 0:  // MODULATE
        out.r = clampU8((tr * vr) >> 7);
        out.g = clampU8((tg * vg) >> 7);
        out.b = clampU8((tb * vb) >> 7);
        out.a = hasAlpha ? clampU8((ta * va) >> 7) : va;
        break;
    case 2:  // HIGHLIGHT
        out.r = clampU8(((tr * vr) >> 7) + va);
        out.g = clampU8(((tg * vg) >> 7) + va);
        out.b = clampU8(((tb * vb) >> 7) + va);
        out.a = hasAlpha ? clampU8(ta + va) : va;
        break;
    case 3:  // HIGHLIGHT2
        out.r = clampU8(((tr * vr) >> 7) + va);
        out.g = clampU8(((tg * vg) >> 7) + va);
        out.b = clampU8(((tb * vb) >> 7) + va);
        out.a = hasAlpha ? ta : va;
        break;
    default:  // DECAL and others
        break;
    }
    return out;
}

uint32_t swizzleClutIndexCSM1(uint32_t index)
{
    return (index & ~0x18u) | ((index & 0x08u) << 1u) | ((index & 0x10u) >> 1u);
}
bool isFourBit(uint8_t psm) { return psm == GS_PSM_T4 || psm == GS_PSM_T4HL || psm == GS_PSM_T4HH; }
bool isEightBit(uint8_t psm) { return psm == GS_PSM_T8 || psm == GS_PSM_T8H; }

uint8_t lerpChannel(uint8_t c00, uint8_t c10, uint8_t c01, uint8_t c11, float fx, float fy)
{
    const float top = static_cast<float>(c00) + (static_cast<float>(c10) - static_cast<float>(c00)) * fx;
    const float bottom = static_cast<float>(c01) + (static_cast<float>(c11) - static_cast<float>(c01)) * fx;
    return clampU8(static_cast<int>(std::lround(top + (bottom - top) * fy)));
}

bool skipRow(int y, int band, int count) { return count > 1 && ((y >> 3) % count) != band; }

// Page geometry (pixels) of a PSM: 32-bit 64x32, 16-bit 64x64, 8-bit 128x64, 4-bit 128x128.
void pageSize(uint8_t psm, uint32_t &w, uint32_t &h)
{
    switch (bitsPerPixel(psm))
    {
    case 16: w = 64; h = 64; break;
    case 8: w = 128; h = 64; break;
    case 4: w = 128; h = 128; break;
    default: w = 64; h = 32; break;
    }
}

}  // namespace

GsRasterBackend::GsRasterBackend()
{
    (void)fns();
    int bands = static_cast<int>(std::thread::hardware_concurrency()) - 3;
    if (const char *env = std::getenv("CVS2_GS_BANDS"))
        bands = std::atoi(env);
    m_bands = std::clamp(bands, 1, 16);
    m_gpu = GsGpuShadow::create();
    m_drawCpu = !m_gpu || m_gpu->cpuDraws();
    for (int i = 1; i < m_bands; ++i)
        m_threads.emplace_back([this, i] { bandLoop(i); });
}

GsRasterBackend::~GsRasterBackend()
{
    {
        std::lock_guard<std::mutex> lock(m_poolMutex);
        m_poolStop = true;
    }
    m_poolWake.notify_all();
    for (auto &t : m_threads)
        t.join();
}

void GsRasterBackend::Initialize(uint8_t *vram, uint32_t vramSize)
{
    m_lib.Initialize(vram, vramSize);
    m_vram = vram;
    m_clut.fill(0u);
    m_clutCbp.fill(0u);
}

void GsRasterBackend::Reset()
{
    m_lib.Reset();
    m_clut.fill(0u);
    m_clutCbp.fill(0u);
}

uint32_t GsRasterBackend::readVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y) const
{
    return fns().read[psm & 0x3Fu](m_vram, base, bw, x, y);
}

void GsRasterBackend::writeVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y, uint32_t value)
{
    fns().write[psm & 0x3Fu](m_vram, base, bw, x, y, value);
}

void GsRasterBackend::LoadClut(const GSTex0Reg &tex0, const GSTexClutReg &texclut)
{
    if (!m_vram || (!isFourBit(tex0.psm) && !isEightBit(tex0.psm)))
        return;
    switch (tex0.cld)
    {
    case 1u: break;
    case 2u: m_clutCbp[0] = tex0.cbp; break;
    case 3u: m_clutCbp[1] = tex0.cbp; break;
    case 4u:
        if (m_clutCbp[0] == tex0.cbp)
            return;
        m_clutCbp[0] = tex0.cbp;
        break;
    case 5u:
        if (m_clutCbp[1] == tex0.cbp)
            return;
        m_clutCbp[1] = tex0.cbp;
        break;
    default: return;  // 0, 6, 7
    }

    const bool fourBit = isFourBit(tex0.psm);
    const bool sixteenBit = tex0.cpsm == GS_PSM_CT16 || tex0.cpsm == GS_PSM_CT16S;
    const bool thirtyTwoBit = tex0.cpsm == GS_PSM_CT32 || tex0.cpsm == GS_PSM_CT24;
    if (!sixteenBit && !thirtyTwoBit)
        return;
    const uint32_t entryCount = fourBit ? 16u : 256u;
    const uint32_t csaMask = sixteenBit ? 0x1Fu : 0x0Fu;
    const uint32_t destinationBase = (static_cast<uint32_t>(tex0.csa) & csaMask) << 4u;
    const bool loadCsm1Suffix = tex0.csm == 0u && thirtyTwoBit && !fourBit;
    const uint32_t firstEntry = loadCsm1Suffix ? destinationBase : 0u;

    for (uint32_t entry = firstEntry; entry < entryCount; ++entry)
    {
        uint32_t sourceX = 0u, sourceY = 0u, sourceWidth = 1u;
        if (tex0.csm == 0u)
        {
            const uint32_t sourceIndex = swizzleClutIndexCSM1(entry);
            sourceX = sourceIndex & 0x0Fu;
            sourceY = sourceIndex >> 4u;
        }
        else
        {
            sourceWidth = texclut.cbw != 0u ? static_cast<uint32_t>(texclut.cbw) : 1u;
            sourceX = (static_cast<uint32_t>(texclut.cou) << 4u) + entry;
            sourceY = static_cast<uint32_t>(texclut.cov);
        }
        const uint32_t raw = readVram(tex0.cpsm, tex0.cbp, sourceWidth, sourceX, sourceY);
        const uint32_t destination = (loadCsm1Suffix ? entry : destinationBase + entry) & (sixteenBit ? 0x1FFu : 0x0FFu);
        if (sixteenBit)
        {
            m_clut[destination] = static_cast<uint16_t>(raw);
        }
        else
        {
            m_clut[destination] = static_cast<uint16_t>(raw & 0xFFFFu);
            m_clut[destination + 256u] = static_cast<uint16_t>(raw >> 16u);
        }
    }
}

namespace {
struct Capture
{
    FILE *f = nullptr;
    bool armed = false, done = false, based = false;
    bool postPending = false, postWritten = false;
    uint64_t flip = 0;
    uint64_t window = 0;
    int64_t startFbp = -1;
    int64_t afterFbp = -1;
    bool seenAfterFbp = false;
    uint32_t draws = 0;
    PortGsCapBase target{};
    std::unordered_map<uint64_t, uint32_t> textures;  // content hash -> id
    Capture()
    {
        const char *path = std::getenv("CVS2_GS_CAPTURE");
        const char *flipEnv = std::getenv("CVS2_GS_CAPTURE_FLIP");
        if (!path || !flipEnv)
            return;
        flip = std::strtoull(flipEnv, nullptr, 0);
        if (const char *span = std::getenv("CVS2_GS_CAPTURE_WINDOW"))
            window = std::strtoull(span, nullptr, 0);
        if (const char *fbp = std::getenv("CVS2_GS_CAPTURE_START_FBP"))
            startFbp = std::strtoll(fbp, nullptr, 0);
        if (const char *fbp = std::getenv("CVS2_GS_CAPTURE_AFTER_FBP"))
            afterFbp = std::strtoll(fbp, nullptr, 0);
        f = std::fopen(path, "wb");
        if (f)
        {
            std::fwrite(PORT_GSCAP_MAGIC, 1, 8, f);
            armed = true;
        }
    }
    void tag(uint32_t t) { std::fwrite(&t, 4, 1, f); }
};
Capture &capture()
{
    static Capture c;
    return c;
}
}  // namespace

// A target switch leaves the first field intact. Snapshot only after the
// submitting run has completed: captureBatch sees every batch before a run
// draws any of them.
static void capturePostIfPending(GsRasterBackend &backend)
{
    Capture &c = capture();
    if (!c.postPending || c.postWritten || !c.f)
        return;
    const PortGsCapBase &b = c.target;
    std::vector<uint32_t> px(static_cast<size_t>(b.w) * b.h);
    const uint32_t base = framePageBaseToBlock(b.fbp);
    for (uint32_t y = 0; y < b.h; ++y)
        for (uint32_t x = 0; x < b.w; ++x)
        {
            uint32_t p = backend.ReadVram(b.psm, base, b.fbw, x, y);
            if (b.psm == GS_PSM_CT16 || b.psm == GS_PSM_CT16S)
                p = rgba5551To8888(static_cast<uint16_t>(p));
            else if (b.psm == GS_PSM_CT24)
                p = (p & 0xFFFFFFu) | 0x80000000u;
            px[static_cast<size_t>(y) * b.w + x] = p;
        }
    c.tag(PORT_GSCAP_POST);
    std::fwrite(&b, sizeof b, 1, c.f);
    std::fwrite(px.data(), 4, px.size(), c.f);
    c.postPending = false;
    c.postWritten = true;
}

// One GS draw as a capture record (port_gscap.h), texture id left 0. Shared by the capture and the GPU backend (P104).
void GsRasterBackend::fillCapDraw(const GSPrimitiveBatch &batch, PortGsCapDraw &d)
{
    const GSDrawState &st = batch.state;
    const auto &ctx = st.context;
    d.prim = static_cast<uint8_t>(st.prim.type);
    d.flags = (st.prim.tme ? 1 : 0) | (st.prim.abe ? 2 : 0) | (st.prim.fst ? 4 : 0) | (st.prim.iip ? 8 : 0) |
              (st.prim.fge ? 16 : 0) | (ctx.tex0.tcc ? 32 : 0) | (st.linearFilter ? 64 : 0);
    d.tfx = ctx.tex0.tfx;
    d.nvtx = batch.vertexCount;
    d.tw = st.textureWidth;
    d.th = st.textureHeight;
    d.fbp = ctx.frame.fbp; d.fbw = ctx.frame.fbw; d.fpsm = ctx.frame.psm; d.fbmsk = ctx.frame.fbmsk;
    d.zbp = ctx.zbuf.zbp; d.zpsm = ctx.zbuf.psm; d.zmsk = ctx.zbuf.zmask ? 1u : 0u;
    d.sx0 = ctx.scissor.x0; d.sx1 = ctx.scissor.x1; d.sy0 = ctx.scissor.y0; d.sy1 = ctx.scissor.y1;
    d.alpha = ctx.alpha; d.test = ctx.test; d.clamp = ctx.clamp;
    d.pabe = st.pabe ? 1u : 0u; d.fba = static_cast<uint32_t>(ctx.fba);
    const float ofx = static_cast<float>(ctx.xyoffset.ofx >> 4), ofy = static_cast<float>(ctx.xyoffset.ofy >> 4);
    for (int i = 0; i < batch.vertexCount && i < 3; ++i)
    {
        const GSVertex &v = batch.vertices[i];
        PortGsCapVtx &o = d.v[i];
        o.x = v.x - ofx; o.y = v.y - ofy; o.z = static_cast<float>(v.z);
        o.s = v.s; o.t = v.t; o.q = v.q;
        o.u = v.u / 16.0f; o.v = v.v / 16.0f;
        o.r = v.r; o.g = v.g; o.b = v.b; o.a = v.a; o.fog = v.fog;
    }
}

// Called for every batch before it is drawn (submission order). Draws while flip_count() == flip are frame flip+1's
// content in this runtime's numbering (flip_count increments when the game calls flFlip).
void GsRasterBackend::captureBatch(const GSPrimitiveBatch &batch)
{
    Capture &c = capture();
    if (!c.armed || c.done)
        return;
    const uint64_t now = flip_count();
    if (now < c.flip - std::min(c.flip, c.window))
        return;
    auto snapshot = [&](uint32_t tag, const PortGsCapBase &b)
    {
        std::vector<uint32_t> px(static_cast<size_t>(b.w) * b.h);
        const uint32_t base = framePageBaseToBlock(b.fbp);
        for (uint32_t y = 0; y < b.h; ++y)
            for (uint32_t x = 0; x < b.w; ++x)
            {
                uint32_t p = readVram(b.psm, base, b.fbw, x, y);
                if (b.psm == GS_PSM_CT16 || b.psm == GS_PSM_CT16S)
                    p = rgba5551To8888(static_cast<uint16_t>(p));
                else if (b.psm == GS_PSM_CT24)
                    p = (p & 0xFFFFFFu) | 0x80000000u;
                px[static_cast<size_t>(y) * b.w + x] = p;
            }
        c.tag(tag);
        std::fwrite(&b, sizeof b, 1, c.f);
        std::fwrite(px.data(), 4, px.size(), c.f);
    };
    if (now > c.flip)
    {
        // The next frame draws to the other buffer, so the captured frame's target is still intact here.
        if (c.based && !c.postWritten)
            snapshot(PORT_GSCAP_POST, c.target);
        PortGsCapFlip fl{c.flip, c.draws, static_cast<uint32_t>(c.textures.size())};
        c.tag(PORT_GSCAP_FLIP);
        std::fwrite(&fl, sizeof fl, 1, c.f);
        std::fclose(c.f);
        c.f = nullptr;
        c.done = true;
        std::fprintf(stderr, "[gscap] flip %llu: %u draws, %zu textures\n", (unsigned long long)fl.flip, fl.draws, c.textures.size());
        return;
    }
    const GSDrawState &st = batch.state;
    const auto &ctx = st.context;
    if (!c.based && c.startFbp >= 0)
    {
        if (c.afterFbp >= 0 && !c.seenAfterFbp)
        {
            c.seenAfterFbp = static_cast<uint32_t>(c.afterFbp) == ctx.frame.fbp;
            return;
        }
        if (static_cast<uint32_t>(c.startFbp) != ctx.frame.fbp)
            return;
    }
    if (c.based && ctx.frame.fbp != c.target.fbp && !c.postWritten)
        c.postPending = true;
    if (!c.based)
    {
        // Target contents before the first draw: frame pixels the game wrote by image transfer (e.g. a movie).
        c.based = true;
        const uint32_t fbw = std::max<uint32_t>(ctx.frame.fbw, 1u);
        c.target = PortGsCapBase{ctx.frame.fbp, fbw, ctx.frame.psm, static_cast<uint16_t>(fbw * 64u),
                                 static_cast<uint16_t>(ctx.scissor.y1 + 1u)};
        snapshot(PORT_GSCAP_BASE, c.target);
    }
    PortGsCapDraw d{};
    fillCapDraw(batch, d);
    if (st.prim.tme)
    {
        // Decode the whole texture through the same sampler the raster uses (point, fst texel centres, no clamp).
        GSDrawState ds = st;
        ds.prim.fst = true;
        ds.context.clamp = 0;
        ds.linearFilter = false;
        const int w = std::max<int>(1, st.textureWidth), h = std::max<int>(1, st.textureHeight);
        std::vector<uint32_t> px(static_cast<size_t>(w) * h);
        uint64_t hash = 1469598103934665603ull ^ (static_cast<uint64_t>(w) << 32 | static_cast<uint32_t>(h));
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
            {
                const uint32_t p = sampleTexture(ds, 0.f, 0.f, 1.f, static_cast<uint16_t>(x * 16), static_cast<uint16_t>(y * 16));
                px[static_cast<size_t>(y) * w + x] = p;
                hash = (hash ^ p) * 1099511628211ull;
            }
        auto it = c.textures.find(hash);
        if (it == c.textures.end())
        {
            const uint32_t id = static_cast<uint32_t>(c.textures.size() + 1);
            it = c.textures.emplace(hash, id).first;
            PortGsCapTex t{id, static_cast<uint16_t>(w), static_cast<uint16_t>(h)};
            c.tag(PORT_GSCAP_TEX);
            std::fwrite(&t, sizeof t, 1, c.f);
            std::fwrite(px.data(), 4, px.size(), c.f);
        }
        d.tex = it->second;
    }
    if (const char *path = std::getenv("CVS2_GS_CAPTURE_TEX_TRACE"))
    {
        static FILE *trace = std::fopen(path, "w");
        if (trace)
        {
            std::fprintf(trace, "%u flip=%llu tex=%u tbp=%u cbp=%u q=%.9g z=%.9g\n",
                         c.draws, static_cast<unsigned long long>(now), d.tex,
                         ctx.tex0.tbp0, ctx.tex0.cbp, d.v[0].q, d.v[0].z);
            std::fflush(trace);
        }
    }
    c.tag(PORT_GSCAP_DRAW);
    std::fwrite(&d, sizeof d, 1, c.f);
    ++c.draws;
}

void GsRasterBackend::Submit(const GSPrimitiveBatch &batch)
{
    if (!m_vram || batch.vertexCount == 0u)
        return;
    captureBatch(batch);
    if (m_gpu)
        m_gpu->record(batch, *this, nullptr);
    drawPrimitive(batch, {0, 1});
    capturePostIfPending(*this);
}

void GsRasterBackend::drawPrimitive(const GSPrimitiveBatch &batch, Band band)
{
    if (!m_drawCpu)   // P143: the GS GPU backend draws (this game never reads rendered memory back, P142)
        return;
    const GSDrawState &state = batch.state;
    switch (state.prim.type)
    {
    case GS_PRIM_SPRITE:
        drawSprite(batch, band);
        break;
    case GS_PRIM_TRIANGLE:
    case GS_PRIM_TRISTRIP:
    case GS_PRIM_TRIFAN:
        drawTriangle(batch, band);
        break;
    case GS_PRIM_LINE:
    case GS_PRIM_LINESTRIP:
        drawLine(batch, band);
        break;
    case GS_PRIM_POINT:
    {
        const GSVertex &v = batch.vertices[0];
        const auto &ctx = state.context;
        int px = static_cast<int>(v.x) - (ctx.xyoffset.ofx >> 4);
        int py = static_cast<int>(v.y) - (ctx.xyoffset.ofy >> 4);
        if (!skipRow(py, band.index, band.count))
            writePixel(state, px, py, static_cast<uint32_t>(v.z), v.r, v.g, v.b, v.a, v.fog);
        break;
    }
    default:
        break;
    }
}

void GsRasterBackend::writePixel(const GSDrawState &state, int x, int y, int z, uint8_t r, uint8_t g, uint8_t b, uint8_t a, uint8_t fog)
{
    const auto &ctx = state.context;
    if (x < ctx.scissor.x0 || x > ctx.scissor.x1 || y < ctx.scissor.y0 || y > ctx.scissor.y1)
        return;

    if (state.prim.fge)
    {
        const uint32_t inverseFog = 255u - fog;
        auto applyFog = [&](uint8_t input, uint8_t fogColor) -> uint8_t
        {
            return static_cast<uint8_t>(((static_cast<uint32_t>(fog) * input) >> 8) + ((inverseFog * fogColor) >> 8));
        };
        r = applyFog(r, state.fogR);
        g = applyFog(g, state.fogG);
        b = applyFog(b, state.fogB);
    }

    const uint32_t fbp = framePageBaseToBlock(ctx.frame.fbp);
    const uint32_t fbw = std::max<uint32_t>(ctx.frame.fbw, 1u);
    const uint32_t fpsm = ctx.frame.psm;
    const uint32_t zbp = framePageBaseToBlock(ctx.zbuf.zbp);
    const uint32_t zpsm = ctx.zbuf.psm;

    const WriteMask mask = classifyAlphaTest(ctx.test, a, static_cast<uint8_t>(fpsm));
    if (!mask.anything())
        return;

    const uint32_t ztestMethod = static_cast<uint32_t>((ctx.test >> 17) & 3u);
    const bool alphaBlendEnabled = state.prim.abe;
    const bool preserveDestinationAlpha = mask.rgb && !mask.alpha && fpsm == GS_PSM_CT32;
    const bool dateNeedsRead = ((ctx.test >> 14) & 0x1u) != 0u && (fpsm == GS_PSM_CT32 || fpsm == GS_PSM_CT16 || fpsm == GS_PSM_CT16S);
    const bool frmw = dateNeedsRead || (mask.framebuffer() && ((ctx.frame.fbmsk != 0) || alphaBlendEnabled || preserveDestinationAlpha));

    uint32_t rawFramebufferPixel = 0;
    uint32_t fbrgba = 0;
    if (frmw)
    {
        rawFramebufferPixel = readVram(fpsm, fbp, fbw, x, y);
        fbrgba = rawFramebufferPixel;
        if (bitsPerPixel(fpsm) == 16)
            fbrgba = rgba5551To8888(fbrgba);
        else if (fpsm == GS_PSM_CT24)
            fbrgba |= 0x80000000u;
    }

    if (!passesDestinationAlphaTest(ctx.test, static_cast<uint8_t>(fpsm), rawFramebufferPixel))
        return;

    bool zpass = false;
    uint32_t storedZ = 0u;
    switch (ztestMethod)
    {
    case 0: zpass = false; break;
    case 1: zpass = true; break;
    case 2:
        storedZ = readVram(zpsm, zbp, fbw, x, y);
        zpass = static_cast<uint32_t>(z) >= storedZ;
        break;
    case 3:
        storedZ = readVram(zpsm, zbp, fbw, x, y);
        zpass = static_cast<uint32_t>(z) > storedZ;
        break;
    }
    if (!zpass)
        return;

    if (mask.framebuffer())
    {
        const uint8_t srcR = r, srcG = g, srcB = b;
        if (state.prim.abe)
        {
            uint8_t dr = fbrgba & 0xFF;
            uint8_t dg = (fbrgba >> 8) & 0xFF;
            uint8_t db = (fbrgba >> 16) & 0xFF;
            uint8_t da = (fbrgba >> 24) & 0xFF;
            if (!(state.pabe && (a & 0x80u) == 0u))
            {
                uint64_t alphaReg = ctx.alpha;
                uint8_t asel = alphaReg & 3;
                uint8_t bsel = (alphaReg >> 2) & 3;
                uint8_t csel = (alphaReg >> 4) & 3;
                uint8_t dsel = (alphaReg >> 6) & 3;
                uint8_t fix = static_cast<uint8_t>((alphaReg >> 32) & 0xFF);
                auto pick = [&](uint8_t sel, int cs, int cd) -> int
                {
                    if (sel == 0)
                        return cs;
                    if (sel == 1)
                        return cd;
                    return 0;
                };
                int cAlpha = (csel == 0) ? a : (csel == 1) ? da : fix;
                r = clampU8(((pick(asel, r, dr) - pick(bsel, r, dr)) * cAlpha >> 7) + pick(dsel, r, dr));
                g = clampU8(((pick(asel, g, dg) - pick(bsel, g, dg)) * cAlpha >> 7) + pick(dsel, g, dg));
                b = clampU8(((pick(asel, b, db) - pick(bsel, b, db)) * cAlpha >> 7) + pick(dsel, b, db));
            }
            else
            {
                r = srcR;
                g = srcG;
                b = srcB;
            }
        }

        if (mask.alpha && (ctx.fba & 0x1ull) != 0ull && ctx.frame.psm != GS_PSM_CT24)
            a = static_cast<uint8_t>(a | 0x80u);

        uint32_t pixel = pack32(r, g, b, a);
        if (ctx.frame.fbmsk != 0)
            pixel = (pixel & ~ctx.frame.fbmsk) | (fbrgba & ctx.frame.fbmsk);
        if (preserveDestinationAlpha)
            pixel = (pixel & 0x00FFFFFFu) | (fbrgba & 0xFF000000u);
        if (bitsPerPixel(fpsm) == 16)
            pixel = rgba8888To5551(pixel);
        writeVram(fpsm, fbp, fbw, x, y, pixel);
    }

    if (mask.depth && !ctx.zbuf.zmask)
        writeVram(zpsm, zbp, fbw, x, y, z);
}

uint32_t GsRasterBackend::lookupClut(const GSDrawState &state, uint8_t index, uint8_t cpsm, uint8_t csm, uint8_t csa, uint8_t sourcePsm) const
{
    const bool sixteenBit = cpsm == GS_PSM_CT16 || cpsm == GS_PSM_CT16S;
    const uint32_t csaMask = sixteenBit ? 0x1Fu : 0x0Fu;
    const uint32_t clutBase = (static_cast<uint32_t>(csa) & csaMask) << 4u;
    const uint32_t sourceIndex = isFourBit(sourcePsm) ? (static_cast<uint32_t>(index) & 0x0Fu) : static_cast<uint32_t>(index);

    uint32_t clutIndex = (clutBase + sourceIndex) & (sixteenBit ? 0x1FFu : 0x0FFu);
    const uint16_t *clut = t_clut ? t_clut : m_clut.data();  // P112: the draw's CLUT snapshot inside a run
    if (!sixteenBit && csm == 0u && isEightBit(sourcePsm))
    {
        const uint32_t block = std::min((sourceIndex & 0xF0u) + clutBase, 240u);
        clutIndex = block + (sourceIndex & 0x0Fu);
    }

    switch (cpsm)
    {
    case GS_PSM_CT32:
    {
        const uint32_t raw = static_cast<uint32_t>(clut[clutIndex]) | (static_cast<uint32_t>(clut[clutIndex + 256u]) << 16u);
        return applyTexa(state.texa, cpsm, raw);
    }
    case GS_PSM_CT24:
    {
        const uint32_t raw = static_cast<uint32_t>(clut[clutIndex]) | (static_cast<uint32_t>(clut[clutIndex + 256u]) << 16u);
        return applyTexa(state.texa, cpsm, raw & 0x00FFFFFFu);
    }
    case GS_PSM_CT16:
    case GS_PSM_CT16S:
        return applyTexa(state.texa, cpsm, rgba5551To8888(clut[clutIndex]));
    default:
        break;
    }
    return 0xFFFF00FFu;
}

uint32_t GsRasterBackend::sampleTexture(const GSDrawState &state, float s, float t, float q, uint16_t u, uint16_t v) const
{
    const auto &ctx = state.context;
    const auto &tex = ctx.tex0;
    const int texW = state.textureWidth;
    const int texH = state.textureHeight;
    const uint64_t clamp = ctx.clamp;
    const uint8_t wrapU = static_cast<uint8_t>(clamp & 0x3u);
    const uint8_t wrapV = static_cast<uint8_t>((clamp >> 2) & 0x3u);
    const uint16_t minU = static_cast<uint16_t>((clamp >> 4) & 0x3FFu);
    const uint16_t maxU = static_cast<uint16_t>((clamp >> 14) & 0x3FFu);
    const uint16_t minV = static_cast<uint16_t>((clamp >> 24) & 0x3FFu);
    const uint16_t maxV = static_cast<uint16_t>((clamp >> 34) & 0x3FFu);

    float texUf, texVf;
    if (state.prim.fst)
    {
        texUf = static_cast<float>(u) / 16.0f;
        texVf = static_cast<float>(v) / 16.0f;
    }
    else
    {
        const float invQ = 1.0f / fabsQ(q);
        texUf = s * invQ * static_cast<float>(texW);
        texVf = t * invQ * static_cast<float>(texH);
    }

    const ReadFn read = fns().read[tex.psm & 0x3Fu];
    auto samplePoint = [&](int sampleU, int sampleV) -> uint32_t
    {
        sampleU = wrapCoord(sampleU, texW, wrapU, minU, maxU);
        sampleV = wrapCoord(sampleV, texH, wrapV, minV, maxV);
        const uint32_t out = read(m_vram, tex.tbp0, tex.tbw, sampleU, sampleV);
        switch (tex.psm)
        {
        case GS_PSM_CT32:
        case GS_PSM_Z32:
        case GS_PSM_CT24:
        case GS_PSM_Z24:
            return applyTexa(state.texa, tex.psm, out);
        case GS_PSM_CT16:
        case GS_PSM_CT16S:
        case GS_PSM_Z16:
        case GS_PSM_Z16S:
            return applyTexa(state.texa, tex.psm, rgba5551To8888(out));
        case GS_PSM_T8:
        case GS_PSM_T8H:
        case GS_PSM_T4:
        case GS_PSM_T4HL:
        case GS_PSM_T4HH:
            return lookupClut(state, static_cast<uint8_t>(out), tex.cpsm, tex.csm, tex.csa, tex.psm);
        }
        return 0xFFFF00FFu;
    };

    if (!state.linearFilter)
        return samplePoint(static_cast<int>(texUf), static_cast<int>(texVf));

    const float sampleU = texUf - 0.5f;
    const float sampleV = texVf - 0.5f;
    const int u0 = static_cast<int>(std::floor(sampleU));
    const int v0 = static_cast<int>(std::floor(sampleV));
    const float fx = sampleU - static_cast<float>(u0);
    const float fy = sampleV - static_cast<float>(v0);
    const uint32_t c00 = samplePoint(u0, v0);
    const uint32_t c10 = samplePoint(u0 + 1, v0);
    const uint32_t c01 = samplePoint(u0, v0 + 1);
    const uint32_t c11 = samplePoint(u0 + 1, v0 + 1);
    uint32_t result = 0;
    for (int shift = 0; shift < 32; shift += 8)
    {
        const uint8_t c = lerpChannel(static_cast<uint8_t>((c00 >> shift) & 0xFFu), static_cast<uint8_t>((c10 >> shift) & 0xFFu),
                                      static_cast<uint8_t>((c01 >> shift) & 0xFFu), static_cast<uint8_t>((c11 >> shift) & 0xFFu), fx, fy);
        result |= static_cast<uint32_t>(c) << shift;
    }
    return result;
}

void GsRasterBackend::drawSprite(const GSPrimitiveBatch &batch, Band band)
{
    const GSDrawState &state = batch.state;
    const GSVertex &v0 = batch.vertices[0];
    const GSVertex &v1 = batch.vertices[1];
    const auto &ctx = state.context;

    int ofx = ctx.xyoffset.ofx >> 4;
    int ofy = ctx.xyoffset.ofy >> 4;
    int x0 = static_cast<int>(v0.x) - ofx;
    int y0 = static_cast<int>(v0.y) - ofy;
    int x1 = static_cast<int>(v1.x) - ofx;
    int y1 = static_cast<int>(v1.y) - ofy;
    uint32_t z1 = static_cast<uint32_t>(v1.z);
    if (x0 > x1)
        std::swap(x0, x1);
    if (y0 > y1)
        std::swap(y0, y1);

    const int unclippedX0 = x0;
    const int unclippedY0 = y0;
    const int spanX = std::max(1, x1 - x0);
    const int spanY = std::max(1, y1 - y0);
    const int unclippedX1 = unclippedX0 + spanX - 1;
    const int unclippedY1 = unclippedY0 + spanY - 1;
    if (unclippedX1 < ctx.scissor.x0 || unclippedX0 > ctx.scissor.x1 ||
        unclippedY1 < ctx.scissor.y0 || unclippedY0 > ctx.scissor.y1)
        return;

    const int drawX0 = clampInt(unclippedX0, ctx.scissor.x0, ctx.scissor.x1);
    const int drawY0 = clampInt(unclippedY0, ctx.scissor.y0, ctx.scissor.y1);
    const int drawX1 = clampInt(unclippedX1, ctx.scissor.x0, ctx.scissor.x1);
    const int drawY1 = clampInt(unclippedY1, ctx.scissor.y0, ctx.scissor.y1);

    uint8_t r = v1.r, g = v1.g, b = v1.b, a = v1.a;

    if (!state.prim.tme)
    {
        for (int y = drawY0; y <= drawY1; ++y)
        {
            if (skipRow(y, band.index, band.count))
                continue;
            for (int x = drawX0; x <= drawX1; ++x)
                writePixel(state, x, y, z1, r, g, b, a, v1.fog);
        }
        return;
    }

    const auto &tex = ctx.tex0;
    const int texW = state.textureWidth;
    const int texH = state.textureHeight;
    float u0f, v0f, u1f, v1f;
    if (state.prim.fst)
    {
        u0f = static_cast<float>(v0.u >> 4);
        v0f = static_cast<float>(v0.v >> 4);
        u1f = static_cast<float>(v1.u >> 4);
        v1f = static_cast<float>(v1.v >> 4);
    }
    else
    {
        const float q0 = fabsQ(v0.q);
        const float q1 = fabsQ(v1.q);
        u0f = (v0.s / q0) * static_cast<float>(texW);
        v0f = (v0.t / q0) * static_cast<float>(texH);
        u1f = (v1.s / q1) * static_cast<float>(texW);
        v1f = (v1.t / q1) * static_cast<float>(texH);
    }
    float spriteW = static_cast<float>(spanX);
    float spriteH = static_cast<float>(spanY);
    if (spriteW < 1.0f)
        spriteW = 1.0f;
    if (spriteH < 1.0f)
        spriteH = 1.0f;

    for (int y = drawY0; y <= drawY1; ++y)
    {
        if (skipRow(y, band.index, band.count))
            continue;
        float ty = (static_cast<float>(y - unclippedY0) + 0.5f) / spriteH;
        float texVf = v0f + (v1f - v0f) * ty;
        for (int x = drawX0; x <= drawX1; ++x)
        {
            float tx = (static_cast<float>(x - unclippedX0) + 0.5f) / spriteW;
            float texUf = u0f + (u1f - u0f) * tx;
            uint32_t texel;
            if (state.prim.fst)
            {
                const int fixedU = static_cast<int>((texUf * 16.0f) + 0.5f);
                const int fixedV = static_cast<int>((texVf * 16.0f) + 0.5f);
                const uint16_t sampleU = static_cast<uint16_t>(clampInt(fixedU, 0, 0xFFFF));
                const uint16_t sampleV = static_cast<uint16_t>(clampInt(fixedV, 0, 0xFFFF));
                texel = sampleTexture(state, 0.0f, 0.0f, 1.0f, sampleU, sampleV);
            }
            else
            {
                texel = sampleTexture(state, texUf / static_cast<float>(texW), texVf / static_cast<float>(texH), 1.0f, 0u, 0u);
            }
            const Combined c = combineTexture(tex, r, g, b, a, static_cast<uint8_t>(texel & 0xFF), static_cast<uint8_t>((texel >> 8) & 0xFF),
                                              static_cast<uint8_t>((texel >> 16) & 0xFF), static_cast<uint8_t>((texel >> 24) & 0xFF));
            writePixel(state, x, y, z1, c.r, c.g, c.b, c.a, v1.fog);
        }
    }
}

void GsRasterBackend::drawTriangle(const GSPrimitiveBatch &batch, Band band)
{
    const GSDrawState &state = batch.state;
    const GSVertex &v0 = batch.vertices[0];
    const GSVertex &v1 = batch.vertices[1];
    const GSVertex &v2 = batch.vertices[2];
    const auto &ctx = state.context;

    int ofx = ctx.xyoffset.ofx >> 4;
    int ofy = ctx.xyoffset.ofy >> 4;
    float fx0 = v0.x - static_cast<float>(ofx);
    float fy0 = v0.y - static_cast<float>(ofy);
    float fx1 = v1.x - static_cast<float>(ofx);
    float fy1 = v1.y - static_cast<float>(ofy);
    float fx2 = v2.x - static_cast<float>(ofx);
    float fy2 = v2.y - static_cast<float>(ofy);

    int minX = static_cast<int>(std::floor(std::min({fx0, fx1, fx2})));
    int maxX = static_cast<int>(std::ceil(std::max({fx0, fx1, fx2})));
    int minY = static_cast<int>(std::floor(std::min({fy0, fy1, fy2})));
    int maxY = static_cast<int>(std::ceil(std::max({fy0, fy1, fy2})));
    minX = clampInt(minX, ctx.scissor.x0, ctx.scissor.x1);
    maxX = clampInt(maxX, ctx.scissor.x0, ctx.scissor.x1);
    minY = clampInt(minY, ctx.scissor.y0, ctx.scissor.y1);
    maxY = clampInt(maxY, ctx.scissor.y0, ctx.scissor.y1);

    float denom = (fy1 - fy2) * (fx0 - fx2) + (fx2 - fx1) * (fy0 - fy2);
    if (std::fabs(denom) < 0.001f)
        return;
    const float winding = (denom < 0.0f) ? -1.0f : 1.0f;
    const float invAbsDenom = 1.0f / std::fabs(denom);
    constexpr float kEdgeEpsilon = 1.0e-4f;

    for (int y = minY; y <= maxY; ++y)
    {
        if (skipRow(y, band.index, band.count))
            continue;
        float py = static_cast<float>(y) + 0.5f;
        for (int x = minX; x <= maxX; ++x)
        {
            float px = static_cast<float>(x) + 0.5f;
            float w0 = (((fy1 - fy2) * (px - fx2) + (fx2 - fx1) * (py - fy2)) * winding) * invAbsDenom;
            float w1 = (((fy2 - fy0) * (px - fx2) + (fx0 - fx2) * (py - fy2)) * winding) * invAbsDenom;
            float w2 = 1.0f - w0 - w1;
            if (w0 < -kEdgeEpsilon || w1 < -kEdgeEpsilon || w2 < -kEdgeEpsilon)
                continue;

            double z = v0.z * w0 + v1.z * w1 + v2.z * w2;
            uint8_t r, g, b, a;
            if (state.prim.iip)
            {
                // Gouraud as v2 plus the two edge gradients: a constant colour stays exact under any FP round
                // mode (draws arrive under FE_TOWARDZERO, where w0 + w1 + w2 falls short of 1 and 128 became 127).
                auto gouraud = [&](uint8_t c0, uint8_t c1, uint8_t c2) -> uint8_t
                { return clampU8(static_cast<int>(c2 + (c0 - c2) * w0 + (c1 - c2) * w1)); };
                r = gouraud(v0.r, v1.r, v2.r);
                g = gouraud(v0.g, v1.g, v2.g);
                b = gouraud(v0.b, v1.b, v2.b);
                a = gouraud(v0.a, v1.a, v2.a);
            }
            else
            {
                r = v2.r;
                g = v2.g;
                b = v2.b;
                a = v2.a;
            }

            if (state.prim.tme)
            {
                float is, it, iq;
                uint16_t iu, iv;
                if (state.prim.fst)
                {
                    iu = static_cast<uint16_t>(v0.u * w0 + v1.u * w1 + v2.u * w2);
                    iv = static_cast<uint16_t>(v0.v * w0 + v1.v * w1 + v2.v * w2);
                    is = 0.0f;
                    it = 0.0f;
                    iq = 1.0f;
                }
                else
                {
                    is = v0.s * w0 + v1.s * w1 + v2.s * w2;
                    it = v0.t * w0 + v1.t * w1 + v2.t * w2;
                    iq = v0.q * w0 + v1.q * w1 + v2.q * w2;
                    iu = 0;
                    iv = 0;
                }
                const uint32_t texel = sampleTexture(state, is, it, iq, iu, iv);
                const Combined c = combineTexture(ctx.tex0, r, g, b, a, static_cast<uint8_t>(texel & 0xFF), static_cast<uint8_t>((texel >> 8) & 0xFF),
                                                  static_cast<uint8_t>((texel >> 16) & 0xFF), static_cast<uint8_t>((texel >> 24) & 0xFF));
                r = c.r;
                g = c.g;
                b = c.b;
                a = c.a;
            }

            const uint8_t fog = clampU8(static_cast<int>(v2.fog + (v0.fog - v2.fog) * w0 + (v1.fog - v2.fog) * w1));
            writePixel(state, x, y, static_cast<uint32_t>(z + 0.5), r, g, b, a, fog);
        }
    }
}

void GsRasterBackend::drawLine(const GSPrimitiveBatch &batch, Band band)
{
    const GSDrawState &state = batch.state;
    const GSVertex &v0 = batch.vertices[0];
    const GSVertex &v1 = batch.vertices[1];
    const auto &ctx = state.context;

    int ofx = ctx.xyoffset.ofx >> 4;
    int ofy = ctx.xyoffset.ofy >> 4;
    int x0 = static_cast<int>(v0.x) - ofx;
    int y0 = static_cast<int>(v0.y) - ofy;
    int x1 = static_cast<int>(v1.x) - ofx;
    int y1 = static_cast<int>(v1.y) - ofy;

    int dx = std::abs(x1 - x0);
    int dy = -std::abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;
    int totalSteps = std::max(std::abs(x1 - x0), std::abs(y1 - y0));
    if (totalSteps == 0)
        totalSteps = 1;
    int step = 0;

    for (;;)
    {
        if (!skipRow(y0, band.index, band.count))
        {
            float t = static_cast<float>(step) / static_cast<float>(totalSteps);
            uint8_t r, g, b, a;
            if (state.prim.iip)
            {
                r = clampU8(static_cast<int>(v0.r + (v1.r - v0.r) * t));
                g = clampU8(static_cast<int>(v0.g + (v1.g - v0.g) * t));
                b = clampU8(static_cast<int>(v0.b + (v1.b - v0.b) * t));
                a = clampU8(static_cast<int>(v0.a + (v1.a - v0.a) * t));
            }
            else
            {
                r = v1.r;
                g = v1.g;
                b = v1.b;
                a = v1.a;
            }
            double z = (v0.z + (v1.z - v0.z) * t);
            const uint8_t fog = clampU8(static_cast<int>(v0.fog + (v1.fog - v0.fog) * t));
            writePixel(state, x0, y0, static_cast<uint32_t>(z), r, g, b, a, fog);
        }

        if (x0 == x1 && y0 == y1)
            break;
        int e2 = 2 * err;
        if (e2 >= dy)
        {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx)
        {
            err += dx;
            y0 += sy;
        }
        ++step;
    }
}

// ---- banded runs -------------------------------------------------------------------------------------

thread_local const uint16_t *GsRasterBackend::t_clut = nullptr;

namespace {

constexpr uint32_t kVramBytes = 4u * 1024u * 1024u;
constexpr uint32_t kPageBytes = 8192u;

// Conservative byte range touched by pixels (0..xmax, y0..y1) of a buffer at block `bp`, width `bw` (x64 px).
// A page index past the row's page count lands in a later page row, so x beyond the width is covered too.
void pixelRange(uint8_t psm, uint32_t bp, uint32_t bw, int xmax, int y0, int y1, uint32_t &begin, uint32_t &end)
{
    uint32_t pw, ph;
    pageSize(psm, pw, ph);
    const uint32_t perRow = std::max<uint32_t>(1u, (std::max<uint32_t>(bw, 1u) * 64u + pw - 1u) / pw);
    const uint32_t first = static_cast<uint32_t>(std::max(y0, 0)) / ph * perRow;
    const uint32_t last = static_cast<uint32_t>(std::max(y1, 0)) / ph * perRow + static_cast<uint32_t>(std::max(xmax, 0)) / pw;
    const uint64_t b = static_cast<uint64_t>(bp) * 256u + static_cast<uint64_t>(first) * kPageBytes;
    const uint64_t e = static_cast<uint64_t>(bp) * 256u + (static_cast<uint64_t>(last) + 1u) * kPageBytes;
    if (e > kVramBytes)  // wraps around VRAM: treat as everything
    {
        begin = 0;
        end = kVramBytes;
        return;
    }
    begin = static_cast<uint32_t>(b);
    end = static_cast<uint32_t>(e);
}

uint32_t targetKey(uint32_t bp, uint32_t bw, uint8_t psm) { return (bp << 12) ^ (bw << 6) ^ psm; }

}  // namespace

bool GsRasterBackend::overlaps(const std::vector<Range> &set, const Range &r, bool sameKeyOk)
{
    for (const Range &o : set)
        if (r.begin < o.end && o.begin < r.end && !(sameKeyOk && o.key == r.key))
            return true;
    return false;
}

uint64_t GsRasterBackend::estimatePixels(const GSPrimitiveBatch &batch)
{
    const auto &sc = batch.state.context.scissor;
    const auto &ctx = batch.state.context;
    const int n = batch.state.prim.type == GS_PRIM_SPRITE ? 2 : (batch.state.prim.type >= GS_PRIM_TRIANGLE ? 3 : 2);
    float minX = 1e9f, maxX = -1e9f, minY = 1e9f, maxY = -1e9f;
    for (int i = 0; i < n; ++i)
    {
        minX = std::min(minX, batch.vertices[i].x);
        maxX = std::max(maxX, batch.vertices[i].x);
        minY = std::min(minY, batch.vertices[i].y);
        maxY = std::max(maxY, batch.vertices[i].y);
    }
    const float ox = static_cast<float>(ctx.xyoffset.ofx >> 4), oy = static_cast<float>(ctx.xyoffset.ofy >> 4);
    const float w = std::min(maxX - ox, static_cast<float>(sc.x1)) - std::max(minX - ox, static_cast<float>(sc.x0)) + 1.0f;
    const float h = std::min(maxY - oy, static_cast<float>(sc.y1)) - std::max(minY - oy, static_cast<float>(sc.y0)) + 1.0f;
    return (w > 0 && h > 0) ? static_cast<uint64_t>(w * h) : 0u;
}

namespace {
// P112 CVS2_GS_STATS=1: how SubmitRun splits the work (printed every 200 flips).
struct RunStats { uint64_t runs, batches, banded, bandedBatches, bandedPixels, small, smallBatches, smallPixels, self, selfPixels, hazards, clutLoads; };
RunStats g_stats{};
uint64_t g_statsFlip = 0;
int g_statsOn = -1;
void reportStats()
{
    if (g_statsOn < 0) g_statsOn = std::getenv("CVS2_GS_STATS") ? 1 : 0;
    if (!g_statsOn) return;
    const uint64_t flip = flip_count();
    if (flip / 200 == g_statsFlip / 200) return;
    g_statsFlip = flip;
    const RunStats &s = g_stats;
    std::fprintf(stderr, "[gs] flip %llu: runs %llu items %llu | banded pieces %llu (%llu draws, %llu px) | small pieces %llu (%llu draws, %llu px) | self-sampling %llu (%llu px) | hazard splits %llu | CLUT loads %llu\n",
                 (unsigned long long)flip, (unsigned long long)s.runs, (unsigned long long)s.batches, (unsigned long long)s.banded,
                 (unsigned long long)s.bandedBatches, (unsigned long long)s.bandedPixels, (unsigned long long)s.small,
                 (unsigned long long)s.smallBatches, (unsigned long long)s.smallPixels, (unsigned long long)s.self,
                 (unsigned long long)s.selfPixels, (unsigned long long)s.hazards, (unsigned long long)s.clutLoads);
    g_stats = {};
}
}  // namespace

void GsRasterBackend::drawRange(const GSPrimitiveBatch *const *batches, const uint16_t *const *cluts, size_t count, Band band)
{
    for (size_t i = 0; i < count; ++i)
        if (batches[i]->vertexCount != 0u)
        {
            t_clut = cluts ? cluts[i] : nullptr;
            drawPrimitive(*batches[i], band);
        }
    t_clut = nullptr;
}

// Splits the run into hazard-free pieces and draws each banded. Within a piece no draw samples (TEX0) memory
// written earlier in the piece, none writes memory sampled earlier, and frame/Z accesses that overlap use the
// same buffer layout (base, width, PSM), so a pixel always maps to the same band and every band sees the
// pixels it owns in submission order. Small pieces are drawn on the calling thread.
// P112: CLUT loads are part of the run. Each runs at its place in the sequence and keeps a snapshot of the CLUT
// that the following draws use (t_clut), so a load no longer ends the run; a load whose CLUT source overlaps
// memory written earlier in the piece draws the piece first, so it reads VRAM as in serial order.
void GsRasterBackend::SubmitRun(const RunItem *items, size_t count, int round)
{
    if (!m_vram || count == 0)
        return;
    for (size_t i = 0; i < count; ++i)
        if (items[i].batch)
            captureBatch(*items[i].batch);
    std::vector<Range> written, sampled;
    std::vector<const GSPrimitiveBatch *> pieceBatches;
    std::vector<uint32_t> pieceClut;
    std::vector<const uint16_t *> clutPointers;
    std::vector<std::array<uint16_t, 512>> &snaps = m_clutSnaps;
    snaps.assign(1, m_clut);
    uint64_t pixels = 0;
    auto flush = [&]()
    {
        const size_t n = pieceBatches.size();
        if (n)
        {
            clutPointers.resize(n);
            for (size_t k = 0; k < n; ++k)
                clutPointers[k] = snaps[pieceClut[k]].data();
            if (m_gpu)  // P104: before the piece draws, VRAM holds what its draws sample
                for (size_t k = 0; k < n; ++k)
                    m_gpu->record(*pieceBatches[k], *this, clutPointers[k]);
            if (m_bands > 1 && pixels >= 8192u)
            {
                ++g_stats.banded; g_stats.bandedBatches += n; g_stats.bandedPixels += pixels;
                runBanded(pieceBatches.data(), clutPointers.data(), n, round);
            }
            else
            {
                ++g_stats.small; g_stats.smallBatches += n; g_stats.smallPixels += pixels;
                drawRange(pieceBatches.data(), clutPointers.data(), n, {0, 1});
            }
        }
        pieceBatches.clear();
        pieceClut.clear();
        pixels = 0;
        written.clear();
        sampled.clear();
        snaps.assign(1, m_clut);
    };

    for (size_t i = 0; i < count; ++i)
    {
        if (!items[i].batch)
        {
            const GSTex0Reg &tex0 = *items[i].tex0;
            const GSTexClutReg &texclut = *items[i].texclut;
            Range source{};
            if (tex0.csm == 0u)
                pixelRange(tex0.cpsm, tex0.cbp, 1u, 15, 0, 15, source.begin, source.end);
            else
                pixelRange(tex0.cpsm, tex0.cbp, texclut.cbw ? texclut.cbw : 1u, (static_cast<int>(texclut.cou) << 4) + 255,
                           texclut.cov, texclut.cov, source.begin, source.end);
            if (overlaps(written, source, false))
            {
                ++g_stats.hazards;
                flush();
            }
            LoadClut(tex0, texclut);
            if (pieceBatches.empty())
                snaps.assign(1, m_clut);
            else
                snaps.push_back(m_clut);
            ++g_stats.clutLoads;
            continue;
        }
        const GSPrimitiveBatch &batch = *items[i].batch;
        const GSDrawState &state = batch.state;
        const auto &ctx = state.context;
        const int sy0 = ctx.scissor.y0, sy1 = ctx.scissor.y1, sx1 = ctx.scissor.x1;

        Range frame{}, zbuf{}, tex{};
        const uint32_t fbw = std::max<uint32_t>(ctx.frame.fbw, 1u);
        const uint32_t fbp = framePageBaseToBlock(ctx.frame.fbp);
        const uint32_t zbp = framePageBaseToBlock(ctx.zbuf.zbp);
        pixelRange(ctx.frame.psm, fbp, fbw, sx1, sy0, sy1, frame.begin, frame.end);
        frame.key = targetKey(fbp, fbw, ctx.frame.psm);
        pixelRange(ctx.zbuf.psm, zbp, fbw, sx1, sy0, sy1, zbuf.begin, zbuf.end);
        zbuf.key = targetKey(zbp, fbw, ctx.zbuf.psm);
        bool hasTex = state.prim.tme;
        if (hasTex)
        {
            const uint64_t clamp = ctx.clamp;
            int umax = state.textureWidth - 1, vmax = state.textureHeight - 1;
            if ((clamp & 0x3u) >= 2u)
                umax = std::max<int>(umax, static_cast<int>(((clamp >> 4) & 0x3FFu) | ((clamp >> 14) & 0x3FFu)));
            if (((clamp >> 2) & 0x3u) >= 2u)
                vmax = std::max<int>(vmax, static_cast<int>(((clamp >> 24) & 0x3FFu) | ((clamp >> 34) & 0x3FFu)));
            pixelRange(ctx.tex0.psm, ctx.tex0.tbp0, ctx.tex0.tbw, umax, 0, vmax, tex.begin, tex.end);
            tex.key = 0;
        }

        // Z is accessed only if tested or written; the frame always counts (conservative).
        const bool usesZ = ((ctx.test >> 17) & 3u) >= 2u || !ctx.zbuf.zmask;
        bool hazard = overlaps(written, frame, true) || (usesZ && overlaps(written, zbuf, true)) ||
                      overlaps(sampled, frame, false) || (usesZ && overlaps(sampled, zbuf, false)) ||
                      (hasTex && overlaps(written, tex, false));
        if (hazard)
        {
            ++g_stats.hazards;
            flush();
        }
        // A draw sampling its own frame or Z buffer depends on pixel order within the draw: draw it alone,
        // in the library's row-major order.
        if (hasTex && (overlaps({frame}, tex, false) || (usesZ && overlaps({zbuf}, tex, false))))
        {
            flush();
            ++g_stats.self; g_stats.selfPixels += estimatePixels(batch);
            const GSPrimitiveBatch *one = &batch;
            const uint16_t *clut = m_clut.data();
            drawRange(&one, &clut, 1, {0, 1});
            continue;
        }
        // P112: a range already in the set adds nothing to the overlap tests; keeping the sets to distinct ranges
        // makes the hazard check linear in the number of buffers instead of draws.
        auto add = [](std::vector<Range> &set, const Range &r) {
            for (const Range &o : set)
                if (o.begin == r.begin && o.end == r.end && o.key == r.key)
                    return;
            set.push_back(r);
        };
        add(written, frame);
        if (usesZ)
            add(written, zbuf);
        if (hasTex)
            add(sampled, tex);
        pieceBatches.push_back(&batch);
        pieceClut.push_back(static_cast<uint32_t>(snaps.size() - 1));
        pixels += estimatePixels(batch);
    }
    flush();
    ++g_stats.runs; g_stats.batches += count;
    reportStats();
    capturePostIfPending(*this);
}

void GsRasterBackend::runBanded(const GSPrimitiveBatch *const *batches, const uint16_t *const *cluts, size_t count, int round)
{
    {
        std::lock_guard<std::mutex> lock(m_poolMutex);
        m_runBatches = batches;
        m_runCluts = cluts;
        m_runCount = count;
        m_runRound = round;
        m_pendingBands = m_bands - 1;
        ++m_generation;
    }
    m_poolWake.notify_all();
    drawRange(batches, cluts, count, {0, m_bands});
    std::unique_lock<std::mutex> lock(m_poolMutex);
    m_poolDone.wait(lock, [this] { return m_pendingBands == 0; });
}

void GsRasterBackend::bandLoop(int index)
{
    uint64_t seen = 0;
    int round = std::fegetround();
    for (;;)
    {
        const GSPrimitiveBatch *const *batches;
        const uint16_t *const *cluts;
        size_t count;
        {
            std::unique_lock<std::mutex> lock(m_poolMutex);
            m_poolWake.wait(lock, [&] { return m_poolStop || m_generation != seen; });
            if (m_poolStop)
                return;
            seen = m_generation;
            batches = m_runBatches;
            cluts = m_runCluts;
            count = m_runCount;
            if (m_runRound != round)
            {
                round = m_runRound;
                std::fesetround(round);
            }
        }
        drawRange(batches, cluts, count, {index, m_bands});
        {
            std::lock_guard<std::mutex> lock(m_poolMutex);
            if (--m_pendingBands == 0)
                m_poolDone.notify_one();
        }
    }
}

}  // namespace cvs2::recomp

// ---- P104 GS GPU backend hooks ---------------------------------------------------------------------------------

namespace cvs2::recomp {

void GsRasterBackend::BeginTransfer(const GSTransferCommand &command)
{
    m_lib.BeginTransfer(command);
    m_xferBegin = m_xferEnd = 0;
    if (m_gpu)  // P142 inventory: every transfer, with the source range of local-to-host and local-to-local
    {
        const GSBitBltBuf &b = command.bitbltbuf;
        uint32_t sb = 0, se = 0, db = 0, de = 0;
        if (command.direction != 0u)
            pixelRange(b.spsm, b.sbp, b.sbw, static_cast<int>(command.trxpos.ssax) + command.trxreg.rrw - 1,
                       command.trxpos.ssay, static_cast<int>(command.trxpos.ssay) + command.trxreg.rrh - 1, sb, se);
        if (command.direction != 1u)
            pixelRange(b.dpsm, b.dbp, b.dbw, static_cast<int>(command.trxpos.dsax) + command.trxreg.rrw - 1,
                       command.trxpos.dsay, static_cast<int>(command.trxpos.dsay) + command.trxreg.rrh - 1, db, de);
        m_gpu->noteTransfer(command.direction, sb, se, db, de, se > sb ? se - sb : 0u);
    }
    if (m_gpu && command.direction != 1u)  // host-to-local or local-to-local: the destination changes
    {
        const GSBitBltBuf &b = command.bitbltbuf;
        pixelRange(b.dpsm, b.dbp, b.dbw, static_cast<int>(command.trxpos.dsax) + command.trxreg.rrw - 1,
                   command.trxpos.dsay, static_cast<int>(command.trxpos.dsay) + command.trxreg.rrh - 1, m_xferBegin, m_xferEnd);
        m_gpu->touch(m_xferBegin, m_xferEnd);
    }
}

void GsRasterBackend::UploadImage(const uint8_t *data, uint32_t sizeBytes)
{
    m_lib.UploadImage(data, sizeBytes);
    if (m_gpu)
        m_gpu->touch(m_xferBegin, m_xferEnd);
}

void GsRasterBackend::WriteVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y, uint32_t value)
{
    m_lib.WriteVram(psm, base, bw, x, y, value);
    if (m_gpu)
    {
        uint32_t b, e;
        pixelRange(static_cast<uint8_t>(psm), base, bw, static_cast<int>(x), static_cast<int>(y), static_cast<int>(y), b, e);
        m_gpu->touch(b, e);
    }
}

bool GsRasterBackend::ClearFramebuffer(const GSContext &context, uint32_t rgba)
{
    if (m_gpu)
    {
        GSDrawState st;
        st.context = context;
        uint32_t b, e;
        targetBytes(st, false, b, e);
        m_gpu->touch(b, e);
    }
    return m_lib.ClearFramebuffer(context, rgba);
}

PresentationFrame GsRasterBackend::Present(const GSPresentationRequest &request)
{
    if (m_gpu)
        m_gpu->present(*this);
    return m_lib.Present(request);
}

void GsRasterBackend::decodeTexture(const GSDrawState &state, const uint16_t *clut, std::vector<uint32_t> &out) const
{
    GSDrawState ds = state;
    ds.prim.fst = true;
    ds.context.clamp = 0;
    ds.linearFilter = false;
    const int w = std::max<int>(1, state.textureWidth), h = std::max<int>(1, state.textureHeight);
    out.resize(static_cast<size_t>(w) * h);
    const uint16_t *saved = t_clut;
    t_clut = clut;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            out[static_cast<size_t>(y) * w + x] = sampleTexture(ds, 0.f, 0.f, 1.f, static_cast<uint16_t>(x * 16), static_cast<uint16_t>(y * 16));
    t_clut = saved;
}

bool GsRasterBackend::decodeIndices(const GSDrawState &state, std::vector<uint8_t> &out) const
{
    const uint8_t psm = state.context.tex0.psm;
    if (!isFourBit(psm) && !isEightBit(psm))
        return false;
    // identity CLUT read as CT32, CSM1, CSA 0: the sampled colour is the index itself
    static const std::array<uint16_t, 512> identity = [] {
        std::array<uint16_t, 512> a{};
        for (int i = 0; i < 256; ++i) a[i] = static_cast<uint16_t>(i);
        return a;
    }();
    GSDrawState ds = state;
    ds.context.tex0.cpsm = GS_PSM_CT32;
    ds.context.tex0.csm = 1;
    ds.context.tex0.csa = 0;
    std::vector<uint32_t> px;
    decodeTexture(ds, identity.data(), px);
    out.resize(px.size());
    for (size_t i = 0; i < px.size(); ++i) out[i] = static_cast<uint8_t>(px[i]);
    return true;
}

uint32_t GsRasterBackend::clutColour(const GSDrawState &state, const uint16_t *clut, uint8_t index) const
{
    const GSTex0Reg &t = state.context.tex0;
    const uint16_t *saved = t_clut;
    t_clut = clut;
    const uint32_t c = lookupClut(state, index, t.cpsm, t.csm, t.csa, t.psm);
    t_clut = saved;
    return c;
}

void GsRasterBackend::textureBytes(const GSDrawState &state, uint32_t &begin, uint32_t &end)
{
    const GSTex0Reg &t = state.context.tex0;
    pixelRange(t.psm, t.tbp0, t.tbw, std::max<int>(1, state.textureWidth) - 1, 0, std::max<int>(1, state.textureHeight) - 1, begin, end);
}

void GsRasterBackend::targetBytes(const GSDrawState &state, bool z, uint32_t &begin, uint32_t &end)
{
    const auto &ctx = state.context;
    const uint32_t fbw = std::max<uint32_t>(ctx.frame.fbw, 1u);
    const int sx1 = std::min<int>(ctx.scissor.x1, static_cast<int>(fbw * 64u) - 1), sy0 = ctx.scissor.y0, sy1 = ctx.scissor.y1;
    if (z)
        pixelRange(ctx.zbuf.psm, framePageBaseToBlock(ctx.zbuf.zbp), fbw, sx1, sy0, sy1, begin, end);
    else
        pixelRange(ctx.frame.psm, framePageBaseToBlock(ctx.frame.fbp), fbw, sx1, sy0, sy1, begin, end);
}

}  // namespace cvs2::recomp
