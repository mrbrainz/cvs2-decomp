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

## Guest memory bootstrap (session 71r, partial flInitialize)

`guest_bootstrap.cpp` implements flInitialize's memory prefix and default-mode
scalar globals through 0x1350F0, from the original assembly. The probe reserves
0x800000..0x1F00000 for the 0x1700000-byte guest malloc replacement, above this
ELF's BSS end 0x71A5A4 and below sp=0x1FFF000. ELF loads overlapping the arena
are rejected. This is a probe arena policy, not the original malloc address.

FMS at 0x45F1F0 has six 32-bit words: base, bottom0, top0, bottom, top,
alignment (fmsInitialize 0x137040). The 0xD00000 system heap comes from the
top, leaving 0xA00000 for bottom allocations. flAllocMemory and flGetFrame
now operate on this guest state. Overflow-sized allocation requests fail with
zero rather than wrapping; invalid/uninitialized FMS fails explicitly.

mflInit 0x2D8B60 and plmemInit 0x137260 establish sysmemmgr 0x54A8E0,
0x3000 descriptors at 0x51A8E0 and 16-byte alignment. The two initial
0x80000-byte TmpBuff allocations use handles 1/2 with 16-byte descriptors
(pointer,size,alignment,flags), as plmemRegisterAlign 0x137350 writes them.
Flush 0x1244D0 selects handle 1. plmalloc/plfree are guest code addresses.
Only scalar mode fields are mirrored to host flPs2State and flWidth/flHeight;
TmpBuff pointers and handles remain solely in guest RAM. No host heap is created.
Default original mode is 640x224 (not native shim's 640x448).

**flInitialize remains incomplete and never returns success.** After this prefix
it throws at the unimplemented sceSifInitRpc continuation 0x106648 (original
JAL 0x1350EC). IOP, GS/framebuffer, later render globals, audio/pad and IRQ setup
remain. This continuation is adapter progress, not execution of the original
sceSifInitRpc body or evidence that main/title progressed. Generated direct
tail-call forwarders remain required alongside runtime overrides.

## IOP/GS/tail bootstrap (session 74r)

`bootstrap_iop_gs` replays flInitialize 0x1350EC..0x1356F8 in original order
through `callback` (which now returns v0 and fails on any
address without a linked body; lookupFunction's fallback is not accepted).
SDK calls reach PS2Recomp's HLE stubs; IRX files come from cdRoot = disc/.
Only scalar state is mirrored to the host: flPs2State+0x38..0x43,
+0x394/0x398 (from state+0x68 bits 0..11 / 12..22) and +0x3C4/0x3C8.
DMA channel handles, flFrameBuf and GS env stay in guest RAM. The sceGsSyncV
wait at 0x135754 needs the EE scheduler: see READINESS 7.6, session 74r.

## EeScheduler main thread (session 76r)

The probe runs main as EeScheduler thread 1 (`reset` + `run`) and stops it with
a 20 s watchdog (exit 4, prints thread snapshots; s80r: `CVS2_PROBE_SECONDS`
sets it, and flFlip entries plus Sys bytes 0..3 are printed once per second). A blocking HLE call must run
on the thread's own context with pc set to a bound resume address; flInitialize
does this for its tail (s77r): `flinit_tail` pushes the probe frame and each of
ps2McInit, ps2TamsndInit, ps2CriadxInit, mlPADInitialize and flPS2VramFullClear
runs as a guest call with ra = its original return address (0x135708/10/18/20/2C),
where `flinit_tail_resume` is bound and issues the next; then sceGsSyncV, which
resumes at 0x13575C (`flinit_resume`).
Synchronous `callback()` continues a child across checkpoint yields, but a
callee that blocks is fatal. recomp_build registers every generated body at its
`case 0x...u:` resume labels before entry points and install() overrides.
The probe calls `rt.syncCoreSubsystems()` after RAM init (s77r): without it the
first GS stub (sceGsResetGraph) binds lazily and resets the IOP after the IRX
loads. It also sets main to priority 1 after `reset`, as crt0's InitThread
0x104CB4 does; ADX copies main's priority into CreateThread. A host step hands
control to a guest call by setting pc/ra and returning: dispatchGuestBranch
returns false and the scheduler continues at pc.
