# Verified matching lessons

Use these as hypotheses; re-score in the current TU and keep full-byte gates.

- Preserve signedness at byte indices. Acc_NewsText matched with a u8 index cast (4a76c1c).
- Try compound addition to change addu operand order without changing behavior: CS_PauseMove012 uses temp_v0 += (u32)arg0 (97a6807).
- Reuse existing function-pointer tables for indirect dispatch; tex_select_sub uses tex_sel_sub_jmp__960 (d5d5691).
- A size-checked union can preserve old byte accesses and a structured symbol+offset view: color_edit_work (910beb6). Requires a separate reviewed TU migration; do not invent fields in a reply.
- Existing renamed static data must be extern, not a new local static: dtx_def_rcvcbf increments cnt_15 (fd898fb).
- Keep TU/header declarations compatible and include common.h/plw.h. Standalone MATCH alone is insufficient (fb94d71).
- Declare ELF-LOCAL functions `static`. `mipsel-linux-gnu-readelf -sW disc/SLUS_202.46` binds 8,709 functions LOCAL; MWCC uses a static callee's known clobber set for callers compiled after its definition (pl04_sp91 0x1D0F60 loads into v1, not v0, once sp6_pos_sub 0x1CF120 is static; bb646454). 1,334 such functions in 242 TUs are now static (60dbdda2, no codegen change). A LOCAL function referenced from an asm data table (asm/data/*.s) or another TU's object cannot be static yet.
- A caller of an unmatched LOCAL callee may be unmatchable until the callee is C and static: the compiler has no clobber set for an INCLUDE_ASM stub. Match callees first (2026-11-14 count: 1,286 caller-to-unmatched-local-callee edges among game INCLUDE_ASM functions).
- Argument load order: a pointer temp to the base object (`p = (u8 *)kb; f(buf, p[0x4D])`) loads the field before the address argument (key_backspace 0x30E0B0); a `volatile` pointer read forces a reload through the incoming a0 before the call (st00_0b_move 0x2CACF0).
- Stale TU externs hide matches: change_cm_disp 0x3136E0 needed `u8` for FONT_MOVE_END, PUB_CURRENT_NO and PUB_DATA_OK (lbu in the target); a cast through `*(u8 *)&X` loses gp-relative addressing, so change the extern (b5cb9da9).
- A `v0 = 0` in a delay slot that reaches the epilogue is a returned `&&` temp: set03/set09_char_move matched as `s32 r = 0; if (... && (r = (s8)(x & 0x80)) == 0) static_callee(...); return r;`, which only works because the static callee's clobber set keeps v0 (cc6996db). Drafts from before the static pass often fail with `function call ... does not match`: pass the K&R static callee's arguments (touroku_nando).
- Stale-draft compile errors are mostly draft-side: of 170 redeclared/implicit-conversion drafts, only replay.c had wrong TU types (replay_ply_ptr u32: sltu in Replay_status 0x19FD90; replay_start_flag u8: lbu). Check the target's load/compare signedness before changing the TU; otherwise fix the draft (c8dc4848).
- PLW+0x3C0 element pointers: `addiu b,wk,0x3C0; addiu p,b,N` (185 sites) is `w = wk->unk_3C0; p = &((u8 *)w)[N];` formed where the target forms it; `(u8 *)wk + 0x3C0 + N` and `&wk->unk_3C0[N]` fold to one addiu (pet1e_char_set 4966600b, pl10_sp66 8e12ed3d; precedent pl02_sp42).
- A switch whose beq/beqz dispatch keeps `nop` in every delay slot: switch on the field expression itself (`switch ((u8) wk->unk_3C5[1])`, no temp) and end every case with `break`, not `return` (win_2000, type04_app 9dd77b51; precedent pl0e_atck).
