#pragma once
// P104/P142/P143: GS GPU backend. CVS2_GS_GPU=on (P143) presents the GPU frame at render scale CVS2_GS_SCALE (1-5 or
// fit) and keeps the CPU raster running for VRAM, hashes and the weave parity. CVS2_GS_GPU=compare draws every frame a second time on the SDL3 GPU
// through the renderer HAL (port_hal.h, GS rules, P83) and compares it with the CPU raster (gs_raster.cpp), which
// stays the authority: VRAM, readbacks and presentation are unchanged, so P68 hashes do not move.
//
// - record() runs on the GS worker for every draw, just before the CPU raster draws it (Submit, or the hazard-free
//   piece of a SubmitRun), so VRAM and the draw's CLUT snapshot are what the draw samples. The texture is decoded
//   with the raster's own sampler (as the P23 capture does) into a cache keyed by TEX0/TEXA/size (+ CLUT content for
//   indexed formats) and invalidated per 8 KiB VRAM page: uploads, local-to-local transfers, VRAM writes and draw
//   targets bump the pages they write (touch()).
// - present() runs on the EE thread from GsRasterBackend::Present, after the worker has drained. The target is the
//   frame buffer most of the frame's draws went to; its VRAM content at its first draw is drawn first (base), then
//   the draws, at render scale 1, read back and compared (RGB) with that buffer in VRAM. Every SDL call is made here.
// Draws to other buffers (off-screen targets), draws whose texture overlaps the target (feedback) and points/lines
// are counted: those are what P142 must handle on the GPU. Logs a line every CVS2_GS_GPU_LOG frames (default 300).
// CVS2_GS_GPU_DUMP=<prefix> CVS2_GS_GPU_DUMP_FLIPS=a,b,... writes <prefix>_<flip>_{gpu,cpu,diff}.png; CVS2_GS_GPU_DUMP_OVER=N
// also dumps the first four frames with more than N px >8 (from flip CVS2_GS_GPU_DUMP_FROM). Each log line is followed by a P142 inventory line: targets
// (F fbp/fbw/psm, Z zbp/psm: draws), draws sampling rendered memory, transfers by direction and readbacks.
#include "runtime/gs/gs_types.h"
#include "../include/port_gscap.h"
#include <array>
#include <cstdint>
#include <memory>
#include <unordered_map>
#include <vector>

namespace cvs2::recomp {
class GsRasterBackend;
class TexturePack;

class GsGpuShadow
{
public:
    static std::unique_ptr<GsGpuShadow> create();   // nullptr unless CVS2_GS_GPU is set
    ~GsGpuShadow();
    void record(const GSPrimitiveBatch &batch, const GsRasterBackend &raster, const uint16_t *clut);
    void touch(uint32_t begin, uint32_t end);
    // P142 inventory: a GS transfer (direction 0 host-to-local, 1 local-to-host, 2 local-to-local) with the byte
    // ranges it reads (src) and writes (dst); counted per log window with whether it reads rendered memory.
    void noteTransfer(uint32_t direction, uint32_t srcBegin, uint32_t srcEnd, uint32_t dstBegin, uint32_t dstEnd, uint32_t bytes);
    void present(const GsRasterBackend &raster);
    // P143 present mode (CVS2_GS_GPU=on): weave the GPU field of frame buffer fbp with the other parity and present it
    // through the P99 window (port_gfx_present_gpu). parity 0/1, mode 0 weave, 1 adaptive, 2 field alone.
    bool presentGpu(uint32_t fbp, int parity, int mode);
    static GsGpuShadow *s_presenter;
    // P143: whether the CPU raster still draws (compare mode, or CVS2_GS_CPU=1 with CVS2_GS_GPU=on)
    bool cpuDraws() const { return !m_present || m_keepCpu; }

private:
    GsGpuShadow() = default;
    struct Tex
    {
        int w = 0, h = 0;            // GS texture size
        int k = 1;                   // P141: px is upscaled k times (Scale2x passes), (w*k) x (h*k)
        std::vector<uint32_t> px;
        uint64_t gen = 0;            // page generation the texture was decoded at
        uint32_t firstPage = 0, lastPage = 0;
        uint32_t handle = 0;         // HAL texture (EE thread)
        uint64_t lastFrame = 0;
    };
    struct Draw
    {
        PortGsCapDraw d;
        std::shared_ptr<Tex> tex;
        uint32_t fogcol;
        uint8_t filter = 0;          // P141 TexFilter for this draw's class
    };
    struct Target
    {
        uint32_t fbp = 0, fbw = 0, psm = 0, w = 0, h = 0;
        std::vector<uint32_t> base;  // contents before the first draw (RGBA8, GS alpha range)
        std::vector<Draw> draws;
        uint32_t feedback = 0;       // draws sampling this buffer's own memory
    };
    std::shared_ptr<Tex> texture(const GSDrawState &st, const GsRasterBackend &raster, const uint16_t *clut, int k);
    void applyPack(TexturePack &pack, const GSDrawState &st, const GsRasterBackend &raster, const uint16_t *clut, Tex &tex);
    Target &target(const GSDrawState &st, const GsRasterBackend &raster);
    bool fresh(const Tex &t) const;
    void compare(const GsRasterBackend &raster, const Target &t, uint64_t flip, int ow, int oh);
    void log(uint64_t flip);
    bool m_present = false;           // P143: CVS2_GS_GPU=on
    bool m_keepCpu = false;           // CVS2_GS_CPU=1: the CPU raster draws too (VRAM frames, hashes, verification)
    int m_scale = 1;                  // render scale (CVS2_GS_SCALE 1..5, 0 = fit to the main display)
    // P141 texture filter per draw class (CVS2_GS_TEXFILTER "sprite=scale4x,poly=bilinear", present mode only):
    // native keeps the GS TEX1 filter, nearest/bilinear force it, scale2x/scale4x upscale the decoded texture at
    // upload (Scale2x once or twice: only existing texel values, so palette colours and alpha tests stay exact).
    enum TexFilter : uint8_t { kNative = 0, kNearest, kBilinear, kScale2, kScale4 };
    uint8_t m_filter[2] = {kNative, kNative};   // [0] sprites (GS PRIM 6), [1] triangles
    uint32_t m_fieldW = 0, m_fieldH = 0;   // virtual size of the last field drawn
    std::vector<uint32_t> m_slotFbp;       // frame buffer kept in each GPU store slot (port_hal_sdl3_store)
    size_t m_nextSlot = 0;

    std::array<uint64_t, 512> m_pageGen{};
    // P142 inventory: which frame buffer / Z buffer last wrote each 8 KiB page (key fbp | psm << 16 | 1 << 31 for Z;
    // 0 = not rendered or replaced by an upload)
    std::array<uint32_t, 512> m_pageOwner{};
    struct Inventory
    {
        std::unordered_map<uint32_t, uint64_t> targets;   // fbp | fbw << 10 | psm << 16 | z << 31 -> draws
        std::unordered_map<uint32_t, uint64_t> rtt;       // owner key of the sampled memory -> textured draws
        uint64_t xfer[3] = {0, 0, 0}, l2hBytes = 0, l2hRendered = 0, l2lRendered = 0, uploadsOverRendered = 0;
    } m_inv;
    uint64_t m_gen = 1;
    std::unordered_map<uint64_t, std::shared_ptr<Tex>> m_cache;
    std::vector<Target> m_targets;    // this frame, in first-draw order
    std::vector<std::shared_ptr<Tex>> m_live;      // textures holding a HAL handle (released on the EE thread)
    uint32_t m_points = 0;            // points/lines this frame (not drawn)

    // EE thread
    bool m_ready = false, m_failed = false;
    uint64_t m_frame = 0;
    std::vector<uint32_t> m_out;
    struct Stats
    {
        uint64_t frames = 0, compared = 0, skipped = 0, draws = 0, offscreenDraws = 0, feedbackDraws = 0, points = 0;
        uint64_t diffPx = 0, bigPx = 0, worstBigPx = 0, worstDelta = 0, exactFrames = 0, texDecoded = 0, texUpscaled = 0;
        uint64_t classDraws[2] = {0, 0}, classScaled[2] = {0, 0}, maxTexW = 0, maxTexH = 0;   // P141: textured draws per class
        uint64_t packTextures = 0, packTiles = 0, packFallbacks = 0;   // P144: textures with pack tiles, tiles drawn, misses
        double packMs = 0;
        double upscaleMs = 0, decodeMs = 0, gpuMs = 0, worstGpuMs = 0;
    } m_stats;
    uint64_t m_logEvery = 300;
    std::vector<uint64_t> m_dumpFlips;
    const char *m_dump = nullptr;
    uint64_t m_dumpOver = 0;          // CVS2_GS_GPU_DUMP_OVER=N: also dump frames with more than N px >8 (at most 4)
    int m_dumpOverLeft = 4;
    uint64_t m_dumpFrom = 0;          // CVS2_GS_GPU_DUMP_FROM=flip: threshold dumps only from that flip
};
// P143: present the GPU frame when CVS2_GS_GPU=on (returns false when the CPU frame must be presented)
bool gs_gpu_present(uint32_t fbp, int parity, int mode);
bool gs_gpu_cpu_draws();   // false when CVS2_GS_GPU=on draws alone (VRAM frames are then not drawn)   // fbp: the frame buffer being presented (8 KiB pages)
}  // namespace cvs2::recomp
