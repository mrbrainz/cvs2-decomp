# Verified matching lessons

Use these as hypotheses; re-score in the current TU and keep full-byte gates.

- Preserve signedness at byte indices. Acc_NewsText matched with a u8 index cast (4a76c1c).
- Try compound addition to change addu operand order without changing behavior: CS_PauseMove012 uses temp_v0 += (u32)arg0 (97a6807).
- Reuse existing function-pointer tables for indirect dispatch; tex_select_sub uses tex_sel_sub_jmp__960 (d5d5691).
- A size-checked union can preserve old byte accesses and a structured symbol+offset view: color_edit_work (910beb6). Requires a separate reviewed TU migration; do not invent fields in a reply.
- Existing renamed static data must be extern, not a new local static: dtx_def_rcvcbf increments cnt_15 (fd898fb).
- Keep TU/header declarations compatible and include common.h/plw.h. Standalone MATCH alone is insufficient (fb94d71).
