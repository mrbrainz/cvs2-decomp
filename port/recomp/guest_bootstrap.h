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
// flInitialize 0x1356FC..0x1357A4: audio/pad, VRAM clear, VSync IRQ, render state.
void bootstrap_tail(uint8_t *ram, R5900Context &ctx, PS2Runtime &rt);
}
