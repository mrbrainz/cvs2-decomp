#pragma once
#include "ps2_runtime.h"
#include <stdexcept>

namespace cvs2::recomp {
constexpr uint32_t ram_size = 0x02000000;
struct Unimplemented : std::runtime_error {
    uint32_t address;
    Unimplemented(uint32_t address, const char *name);
};
// All pointers crossing this boundary are guest addresses. No host PLW/FMS casts.
uint8_t *span(uint8_t *ram, uint32_t address, uint32_t size);
uint32_t word(const R5900Context &ctx, unsigned reg);
void result(R5900Context &ctx, uint32_t value);
uint32_t callback(uint8_t *ram, R5900Context &ctx, PS2Runtime &runtime,
              uint32_t address, const uint32_t *args, unsigned count);
void install(PS2Runtime &runtime);
// P05 sound_hle.cpp: sd*N driver entry points -> host_snd; CVS2_SOUND=0 disables. Returns bindings installed.
int install_sound(PS2Runtime &runtime, const char *disc_root);
// P93: install_sound reports whether the sound driver HLE is bound (the IOP sound modules then idle).
void set_sound_hle(bool active);
// P91 vu1_trace.cpp: CVS2_VU1_TRACE=<dir> [CVS2_VU1_TRACE_FLIPS=A-B] records VU1 executions (MSCAL/MSCNT);
// CVS2_VU1_REPLAY=<file|dir> replays them on a fresh runtime (exit 0 = identical output). finish writes the inventory.
void vu1_trace_install(PS2Runtime &runtime);
bool vu1_trace_active();
void vu1_trace_finish();
int vu1_replay(PS2Runtime &runtime, uint8_t *ram, const char *path);
// flFlip 0x1358F0 entries since install (s80r probe frame counter).
uint64_t flip_count();
// Called on each flFlip entry with the new count, before the guest body (s80r2).
extern void (*on_flip)(uint64_t count);
// Called on each flFlip return with count and runtime pointer (for host display/capture).
extern void (*on_flip_post)(uint64_t count, PS2Runtime *rt);
}
