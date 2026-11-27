#pragma once
// P51: our own GS raster backend, built only on PS2Recomp's public GSRasterBackend interface (the library is
// never edited). Draws (Submit) and CLUT loads are reimplemented here from a read of the library's
// GSCpuBackend, with the same expressions and types so every pixel comes out bit-identical, plus two speed-ups:
//  1) texture and CLUT reads go straight to VRAM through the public GSMem::Read* functions (the library reads
//     textures through an 8 KiB page copy that is re-copied on every page miss);
//  2) SubmitRun() draws a run of batches on N band threads, each owning rows with ((y >> 3) % N) == band.
//     Every pixel is computed from its own coordinates only, so the result does not depend on N, provided
//     the run has no hazard between its draws (see SubmitRun in gs_raster.cpp).
//     P112: a run also carries the CLUT loads between its draws; each draw uses the CLUT snapshot taken at its
//     place in the sequence, so model parts with their own CLUT are banded together.
// Every other call (transfers, uploads, clears, presentation, VRAM access) is forwarded to a stock
// GSCpuBackend that shares the same VRAM. CVS2_GS_BANDS=<n> sets the band count (1 = no banding).

#include "runtime/gs/gs_backend.h"
#include "runtime/gs/gs_cpu_backend.h"

#include <array>
#include <memory>
#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <thread>
#include <vector>

struct PortGsCapDraw;

namespace cvs2::recomp {
class GsGpuShadow;

class GsRasterBackend final : public GSRasterBackend
{
public:
    GsRasterBackend();
    ~GsRasterBackend() override;

    void Initialize(uint8_t *vram, uint32_t vramSize) override;
    void Reset() override;
    void Submit(const GSPrimitiveBatch &batch) override;
    void LoadClut(const GSTex0Reg &tex0, const GSTexClutReg &texclut) override;
    void BeginTransfer(const GSTransferCommand &command) override;
    void UploadImage(const uint8_t *data, uint32_t sizeBytes) override;
    void Flush() override { m_lib.Flush(); }
    void TextureFlush() override { m_lib.TextureFlush(); }
    void Sync(GSSyncReason reason) override { m_lib.Sync(reason); }
    PresentationFrame Present(const GSPresentationRequest &request) override;
    bool ClearFramebuffer(const GSContext &context, uint32_t rgba) override;
    uint32_t ConsumeLocalToHostBytes(uint8_t *dst, uint32_t maxBytes) override { return m_lib.ConsumeLocalToHostBytes(dst, maxBytes); }
    uint32_t ReadVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y) const override { return m_lib.ReadVram(psm, base, bw, x, y); }
    void WriteVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y, uint32_t value) override;
    void SnapshotVram(std::vector<uint8_t> &out) const override { m_lib.SnapshotVram(out); }
    GSTransferSnapshot GetTransferSnapshot() const override { return m_lib.GetTransferSnapshot(); }

    // One step of a run: a draw (batch) or a CLUT load (batch == nullptr, tex0 and texclut set).
    struct RunItem { const GSPrimitiveBatch *batch; const GSTex0Reg *tex0; const GSTexClutReg *texclut; };
    // Do items[0..count) in order, as consecutive Submit/LoadClut calls would, under FP rounding mode `round`.
    void SubmitRun(const RunItem *items, size_t count, int round);
    int bands() const { return m_bands; }
    // P104 GPU backend helpers (gs_gpu.cpp). A draw as a capture record (texture id 0).
    static void fillCapDraw(const GSPrimitiveBatch &batch, PortGsCapDraw &d);
    // Decode the draw's whole texture (point, texel centres, no clamp) with the given CLUT (nullptr: current CLUT).
    void decodeTexture(const GSDrawState &state, const uint16_t *clut, std::vector<uint32_t> &out) const;
    // P144: palette indices of a T4/T8 texture (one byte a texel, same layout as decodeTexture); false for other formats.
    bool decodeIndices(const GSDrawState &state, std::vector<uint8_t> &out) const;
    // P144: the colour the draw's CLUT gives index i (as decodeTexture would sample it), clut nullptr: current CLUT.
    uint32_t clutColour(const GSDrawState &state, const uint16_t *clut, uint8_t index) const;
    // Conservative VRAM byte ranges [begin, end) of a draw's texture and of its frame and Z buffers.
    static void textureBytes(const GSDrawState &state, uint32_t &begin, uint32_t &end);
    static void targetBytes(const GSDrawState &state, bool z, uint32_t &begin, uint32_t &end);
    const std::array<uint16_t, 512> &clut() const { return m_clut; }

private:
    struct Band { int index; int count; };
    struct Range { uint32_t begin, end; uint32_t key; };

    void drawRange(const GSPrimitiveBatch *const *batches, const uint16_t *const *cluts, size_t count, Band band);
    // P23: CVS2_GS_CAPTURE=<path> CVS2_GS_CAPTURE_FLIP=<n> records the draws of flip n (port/include/port_gscap.h).
    void captureBatch(const GSPrimitiveBatch &batch);
    void drawPrimitive(const GSPrimitiveBatch &batch, Band band);
    void drawSprite(const GSPrimitiveBatch &batch, Band band);
    void drawTriangle(const GSPrimitiveBatch &batch, Band band);
    void drawLine(const GSPrimitiveBatch &batch, Band band);
    void writePixel(const GSDrawState &state, int x, int y, int z, uint8_t r, uint8_t g, uint8_t b, uint8_t a, uint8_t fog);
    uint32_t sampleTexture(const GSDrawState &state, float s, float t, float q, uint16_t u, uint16_t v) const;
    uint32_t lookupClut(const GSDrawState &state, uint8_t index, uint8_t cpsm, uint8_t csm, uint8_t csa, uint8_t sourcePsm) const;
    uint32_t readVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y) const;
    void writeVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y, uint32_t value);

    // Hazard tracking for SubmitRun.
    static bool overlaps(const std::vector<Range> &set, const Range &r, bool sameKeyOk);
    static uint64_t estimatePixels(const GSPrimitiveBatch &batch);
    void runBanded(const GSPrimitiveBatch *const *batches, const uint16_t *const *cluts, size_t count, int round);
    void bandLoop(int index);

    GSCpuBackend m_lib;
    std::unique_ptr<GsGpuShadow> m_gpu;   // P104: CVS2_GS_GPU=compare
    bool m_drawCpu = true;                // P143: false when the GPU draws the frames alone (CVS2_GS_GPU=on)
    uint32_t m_xferBegin = 0, m_xferEnd = 0; // destination bytes of the current host-to-local transfer
    uint8_t *m_vram = nullptr;
    std::array<uint16_t, 512> m_clut{};
    std::array<uint32_t, 2> m_clutCbp{};
    std::vector<std::array<uint16_t, 512>> m_clutSnaps;  // P112: CLUT versions of the current piece
    static thread_local const uint16_t *t_clut;          // CLUT of the draw this thread is drawing (null: m_clut)

    int m_bands = 1;
    std::vector<std::thread> m_threads;
    std::mutex m_poolMutex;
    std::condition_variable m_poolWake;
    std::condition_variable m_poolDone;
    uint64_t m_generation = 0;
    int m_pendingBands = 0;
    bool m_poolStop = false;
    const GSPrimitiveBatch *const *m_runBatches = nullptr;
    const uint16_t *const *m_runCluts = nullptr;
    size_t m_runCount = 0;
    int m_runRound = 0;
};

}  // namespace cvs2::recomp
