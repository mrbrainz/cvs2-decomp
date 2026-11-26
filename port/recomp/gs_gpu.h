#pragma once
// P104: GS GPU backend, step 1 (1x, shadow). CVS2_GS_GPU=compare draws every frame a second time on the SDL3 GPU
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
// CVS2_GS_GPU_DUMP=<prefix> CVS2_GS_GPU_DUMP_FLIPS=a,b,... writes <prefix>_<flip>_{gpu,cpu,diff}.png.
#include "runtime/gs/gs_types.h"
#include "../include/port_gscap.h"
#include <array>
#include <cstdint>
#include <memory>
#include <unordered_map>
#include <vector>

namespace cvs2::recomp {
class GsRasterBackend;

class GsGpuShadow
{
public:
    static std::unique_ptr<GsGpuShadow> create();   // nullptr unless CVS2_GS_GPU is set
    ~GsGpuShadow();
    void record(const GSPrimitiveBatch &batch, const GsRasterBackend &raster, const uint16_t *clut);
    void touch(uint32_t begin, uint32_t end);
    void present(const GsRasterBackend &raster);

private:
    GsGpuShadow() = default;
    struct Tex
    {
        int w = 0, h = 0;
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
    };
    struct Target
    {
        uint32_t fbp = 0, fbw = 0, psm = 0, w = 0, h = 0;
        std::vector<uint32_t> base;  // contents before the first draw (RGBA8, GS alpha range)
        std::vector<Draw> draws;
        uint32_t feedback = 0;       // draws sampling this buffer's own memory
    };
    std::shared_ptr<Tex> texture(const GSDrawState &st, const GsRasterBackend &raster, const uint16_t *clut);
    Target &target(const GSDrawState &st, const GsRasterBackend &raster);
    bool fresh(const Tex &t) const;

    std::array<uint64_t, 512> m_pageGen{};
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
        uint64_t diffPx = 0, bigPx = 0, worstBigPx = 0, worstDelta = 0, exactFrames = 0, texDecoded = 0;
        double decodeMs = 0, gpuMs = 0, worstGpuMs = 0;
    } m_stats;
    uint64_t m_logEvery = 300;
    std::vector<uint64_t> m_dumpFlips;
    const char *m_dump = nullptr;
};
}  // namespace cvs2::recomp
