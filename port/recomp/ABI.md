# Override ABI v1 (session 70r)

Entry point: `void(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)`.
`PS2Runtime::replaceFunction(guest_pc, thunk)` updates the same dense dispatch
map used by recompiled JAL/JALR. Install after the generated registration.
The caller has executed its delay slot and set guest `$ra` before dispatch.
A normal thunk sets `ctx->pc` to `$ra`; a failure throws before returning.

- Read integer arguments from the low 32 bits of a0..a3 (r4..r7). More arguments
  need a separately verified signature; do not guess stack offsets. Float-only
  functions flTan/flArcTan use f12; flPow uses f12/f13 (the original functions
  tail-jump to tanf/atanf/powf). Float result is f0. Integer result is v0,
  sign-extended through bit 63, preserving the upper 64 bits of the EE register.
- All pointers in guest registers, RAM and callback tables remain 32-bit guest
  addresses. `span` accepts physical RAM and KSEG0/KSEG1 aliases, rejects null,
  MMIO, wraparound and spans outside 32 MB. Pointer-returning shims must allocate
  inside guest RAM or maintain a verified guest handle; truncating malloc pointers
  is forbidden. Null and zero-length semantics belong to each individual thunk.
- Structs retain disc layout. Never cast guest FMSFrame, PLW, clay, motion or
  texture structs to host structs. FMSFrame has a 32-bit pointer, unlike the host
  shim's uintptr_t. Host globals also require explicit guest synchronization.
- `callback` supports synchronous void callbacks with up to four integer args.
  It copies the paused context, passes guest addresses, dispatches through the
  same runtime map, and preserves the original registers/control state. Guest
  RAM effects survive. A return must land on the saved `$ra`; a yield throws.
  Callback return values, asynchronous/IRQ callbacks, and nested stack allocation
  are not supported yet; callers must not use this helper for those signatures.
- Unimplemented adapters throw `Unimplemented` with name and guest entry address.
  They do not return success or silently invoke SDK fallback handlers.

## Main init boundary

`tools/recomp_closure.py` walks direct generated dispatch and tail-call edges from main's
pre-loop callees: flInitialize 0x134D00, flSetRenderState 0x126A10,
CS_System_Init 0x144F00, CS_InitLoad 0x13C410, VBlankInIrq 0x13C050,
SysTransReset 0x2D7C80. Stops at fl* names: 452 addresses, 30 boundaries.
This is a direct-edge inventory, not a complete indirect-call closure.

`init_thunks.cpp` implements flMemcpy (checked guest byte spans), flCompact
(nonmoving profile), flPS2SetDispalyXY and three scalar math shims. The other
24 adapters fail explicitly. In particular flInitialize must initialize a guest
heap and mirror guest flPs2State/globals before it can safely call host semantics;
the existing host flInitialize alone cannot do that. These are implementation
blockers, not evidence that boot/title is working.
