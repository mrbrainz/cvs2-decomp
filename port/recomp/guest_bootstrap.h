#pragma once
#include "override_abi.h"
namespace cvs2::recomp {
// Probe-owned arena: above ELF/BSS end 0x71A5A4, below stack 0x1FFF000.
constexpr uint32_t guest_heap = 0x800000;
void bootstrap_memory(uint8_t *ram);
uint32_t guest_alloc(uint8_t *ram, uint32_t size);
void guest_frame(uint8_t *ram, uint32_t frame);
// flInitialize 0x1350EC..0x1356F8: IOP, GS reset/double buffer, DMA, framebuffer.
void bootstrap_iop_gs(uint8_t *ram, R5900Context &ctx, PS2Runtime &rt);
// flInitialize 0x1356FC..0x135750: audio/pad, VRAM clear.
void bootstrap_tail(uint8_t *ram, R5900Context &ctx, PS2Runtime &rt);
// 0x135754: push a probe frame and wait in sceGsSyncV on the thread context.
// Under EeScheduler the wait may unwind; the thread resumes at 0x13575C.
void flinit_wait(uint8_t *ram, R5900Context &ctx, PS2Runtime &rt);
// Bound at 0x13575C: field check, VSync callback, render state, return 1.
void flinit_resume(uint8_t *ram, R5900Context *ctx, PS2Runtime *rt);
}
