// P94 frame pacing: guest vsync ticks held to the host clock (see port/recomp/README.md "Frame pacing (P94)").
#pragma once
#include <cstdint>
class PS2Runtime;
namespace cvs2::recomp {
// Wraps sceGsResetGraph 0x1001A8 to record the guest display mode (call from install()).
void install_pacing(PS2Runtime &rt);
// Called from the guest VBlank handler override (0x1357C0) once per processed VBlankStart, before the guest body.
// Sleeps until the tick's host deadline; never skips guest work when the host is late.
void pace_vblank(const uint8_t *ram, PS2Runtime *rt);
}
