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
// flInitialize 0x1356FC..0x135754 on the thread context: push a probe frame,
// then memcard/sound/ADX/pad init and VRAM clear as guest calls returning to
// flinit_tail_resume, then the sceGsSyncV wait (resumes at 0x13575C).
void flinit_tail(uint8_t *ram, R5900Context &ctx, PS2Runtime &rt);
// Bound at the tail return addresses 0x135708/10/18/20/2C.
void flinit_tail_resume(uint8_t *ram, R5900Context *ctx, PS2Runtime *rt);
// Bound at 0x13575C: field check, VSync callback, render state, return 1.
void flinit_resume(uint8_t *ram, R5900Context *ctx, PS2Runtime *rt);
}
