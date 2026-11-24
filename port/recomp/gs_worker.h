#pragma once
// P51: GS rasteriser on its own thread, built on PS2Recomp's public GSRasterBackend interface (the library
// itself is never edited). Commands that only change GS memory (draws, CLUT loads, transfers, uploads, VRAM
// writes) are queued in order to one worker; every call that returns data or presents drains the queue and
// then runs on the caller's thread while the worker is idle, so the inner backend sees the same call
// sequence as without the worker. Each command carries the caller's FP rounding mode (FPCR is per thread;
// PS2Recomp's VU1 interpreter submits XGKICK draws under FE_TOWARDZERO). CVS2_GS_SYNC=1 disables the worker.
// P112: CLUT loads, Flush and TextureFlush no longer end a run of draws (see workerLoop and SubmitRun), so the
// draws of many VU1 kicks are banded together. CVS2_GS_JOIN=0 restores the P51 runs; CVS2_GS_STATS=1 logs why
// runs end.

#include "gs_raster.h"
#include "runtime/gs/gs_backend.h"

#include <cfenv>
#include <cstdio>
#include <condition_variable>
#include <cstdlib>
#include <memory>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>

namespace cvs2::recomp {

class GsWorkerBackend final : public GSRasterBackend
{
public:
    explicit GsWorkerBackend(std::unique_ptr<GSRasterBackend> inner) : m_inner(std::move(inner))
    {
        m_raster = dynamic_cast<GsRasterBackend *>(m_inner.get());  // ours: runs of draws go to SubmitRun
        const char *env = std::getenv("CVS2_GS_SYNC");
        m_threaded = !(env && env[0] == '1');
        if (const char *join = std::getenv("CVS2_GS_JOIN"))
            m_joinFlushes = m_joinCluts = join[0] != '0';
        if (m_threaded)
            m_worker = std::thread([this] { workerLoop(); });
    }
    ~GsWorkerBackend() override
    {
        if (!m_threaded)
            return;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_stop = true;
        }
        m_wake.notify_one();
        m_worker.join();
    }

    void Initialize(uint8_t *vram, uint32_t vramSize) override { drain(); m_inner->Initialize(vram, vramSize); }
    void Reset() override { drain(); m_inner->Reset(); }
    void Submit(const GSPrimitiveBatch &batch) override { Command c; c.kind = Kind::Submit; c.batch = batch; push(std::move(c)); }
    void LoadClut(const GSTex0Reg &tex0, const GSTexClutReg &texclut) override
    {
        Command c; c.kind = Kind::LoadClut; c.tex0 = tex0; c.texclut = texclut; push(std::move(c));
    }
    void BeginTransfer(const GSTransferCommand &command) override { Command c; c.kind = Kind::BeginTransfer; c.transfer = command; push(std::move(c)); }
    void UploadImage(const uint8_t *data, uint32_t sizeBytes) override
    {
        if (!m_threaded) { m_inner->UploadImage(data, sizeBytes); return; }
        Command c; c.kind = Kind::UploadImage;
        if (data && sizeBytes) c.bytes.assign(data, data + sizeBytes);
        push(std::move(c));
    }
    void Flush() override { Command c; c.kind = Kind::Flush; push(std::move(c)); }
    void TextureFlush() override { Command c; c.kind = Kind::TextureFlush; push(std::move(c)); }
    void WriteVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y, uint32_t value) override
    {
        Command c; c.kind = Kind::WriteVram; c.w[0] = psm; c.w[1] = base; c.w[2] = bw; c.w[3] = x; c.w[4] = y; c.w[5] = value;
        push(std::move(c));
    }

    void Sync(GSSyncReason reason) override { drain(); m_inner->Sync(reason); }
    PresentationFrame Present(const GSPresentationRequest &request) override { drain(); return m_inner->Present(request); }
    bool ClearFramebuffer(const GSContext &context, uint32_t rgba) override { drain(); return m_inner->ClearFramebuffer(context, rgba); }
    uint32_t ConsumeLocalToHostBytes(uint8_t *dst, uint32_t maxBytes) override { drain(); return m_inner->ConsumeLocalToHostBytes(dst, maxBytes); }
    uint32_t ReadVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y) const override { drain(); return m_inner->ReadVram(psm, base, bw, x, y); }
    void SnapshotVram(std::vector<uint8_t> &out) const override { drain(); m_inner->SnapshotVram(out); }
    GSTransferSnapshot GetTransferSnapshot() const override { drain(); return m_inner->GetTransferSnapshot(); }

private:
    enum class Kind : uint8_t { Submit, LoadClut, BeginTransfer, UploadImage, Flush, TextureFlush, WriteVram };
    struct Command
    {
        Kind kind = Kind::Flush;
        GSPrimitiveBatch batch{};
        GSTex0Reg tex0{};
        GSTexClutReg texclut{};
        GSTransferCommand transfer{};
        std::vector<uint8_t> bytes;
        uint32_t w[6] = {};
        int round = FE_TONEAREST;
    };

    void execute(Command &c)
    {
        switch (c.kind)
        {
        case Kind::Submit: m_inner->Submit(c.batch); break;
        case Kind::LoadClut: m_inner->LoadClut(c.tex0, c.texclut); break;
        case Kind::BeginTransfer: m_inner->BeginTransfer(c.transfer); break;
        case Kind::UploadImage: m_inner->UploadImage(c.bytes.data(), static_cast<uint32_t>(c.bytes.size())); break;
        case Kind::Flush: m_inner->Flush(); break;
        case Kind::TextureFlush: m_inner->TextureFlush(); break;
        case Kind::WriteVram: m_inner->WriteVram(c.w[0], c.w[1], c.w[2], c.w[3], c.w[4], c.w[5]); break;
        }
    }
    void push(Command &&c)
    {
        if (!m_threaded) { execute(c); return; }
        c.round = std::fegetround();
        bool wake = false;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_pending.push_back(std::move(c));
            wake = m_pending.size() == 1u;
        }
        if (wake)
            m_wake.notify_one();
    }
    void drain() const
    {
        if (!m_threaded)
            return;
        std::unique_lock<std::mutex> lock(m_mutex);
        m_idle.wait(lock, [this] { return m_pending.empty() && !m_busy; });
    }
    void workerLoop()
    {
        std::vector<Command> work;
        std::vector<GsRasterBackend::RunItem> run;
        int round = std::fegetround();
        for (;;)
        {
            {
                std::unique_lock<std::mutex> lock(m_mutex);
                m_busy = false;
                if (m_pending.empty())
                    m_idle.notify_all();
                m_wake.wait(lock, [this] { return m_stop || !m_pending.empty(); });
                if (m_stop && m_pending.empty())
                    return;
                work.swap(m_pending);
                m_busy = true;
            }
            for (size_t i = 0; i < work.size();)
            {
                Command &c = work[i];
                if (c.round != round)
                {
                    std::fesetround(c.round);
                    round = c.round;
                }
                if (m_raster && c.kind == Kind::Submit)
                {
                    // A run of consecutive draws under one rounding mode is drawn banded (gs_raster.cpp).
                    // P112: CLUT loads go into the run (SubmitRun keeps a CLUT snapshot per draw). Flush and
                    // TextureFlush inside it do not end it either: GSCpuBackend::Flush is empty and
                    // TextureFlush only invalidates the library's texture page cache, which GsRasterBackend's draws
                    // never read (they sample VRAM directly), so running them before the run's draws changes nothing.
                    run.clear();
                    size_t j = i;
                    for (; j < work.size() && work[j].round == round; ++j)
                    {
                        Command &w = work[j];
                        if (w.kind == Kind::Submit)
                            run.push_back({&w.batch, nullptr, nullptr});
                        else if (m_joinCluts && w.kind == Kind::LoadClut)
                            run.push_back({nullptr, &w.tex0, &w.texclut});
                        else if (m_joinFlushes && (w.kind == Kind::Flush || w.kind == Kind::TextureFlush))
                            execute(w);
                        else
                            break;
                    }
                    m_raster->SubmitRun(run.data(), run.size(), round);
                    if (m_stats)
                    {
                        const int reason = j >= work.size() ? 7 : work[j].round != round ? 8 : static_cast<int>(work[j].kind);
                        ++m_runEnd[reason];
                        if (++m_runEndCount % 20000 == 0)
                        {
                            std::fprintf(stderr, "[gs] run ends: queue %llu round %llu draw %llu clut %llu transfer %llu upload %llu flush %llu texflush %llu vram %llu\n",
                                         (unsigned long long)m_runEnd[7], (unsigned long long)m_runEnd[8], (unsigned long long)m_runEnd[0],
                                         (unsigned long long)m_runEnd[1], (unsigned long long)m_runEnd[2], (unsigned long long)m_runEnd[3],
                                         (unsigned long long)m_runEnd[4], (unsigned long long)m_runEnd[5], (unsigned long long)m_runEnd[6]);
                            for (auto &n : m_runEnd) n = 0;
                        }
                    }
                    i = j;
                    continue;
                }
                execute(c);
                ++i;
            }
            work.clear();
        }
    }

    std::unique_ptr<GSRasterBackend> m_inner;
    GsRasterBackend *m_raster = nullptr;
    bool m_threaded = true;
    std::thread m_worker;
    mutable std::mutex m_mutex;
    std::condition_variable m_wake;
    mutable std::condition_variable m_idle;
    std::vector<Command> m_pending;
    bool m_joinFlushes = true;
    bool m_joinCluts = true;
    bool m_stats = std::getenv("CVS2_GS_STATS") != nullptr;
    uint64_t m_runEnd[9] = {};
    uint64_t m_runEndCount = 0;
    bool m_busy = false;
    bool m_stop = false;
};

}  // namespace cvs2::recomp
