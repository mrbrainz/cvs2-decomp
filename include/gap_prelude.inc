.include "macro.inc"
.set noreorder
.set noat

# Jump-table targets stay plain local labels: global ones make GNU as emit
# R_MIPS_PC16 relocs for branches that break at link time. The tables in
# asm/data use raw addresses instead (tools/fix_jtbl.py).
.purgem jlabel
.macro jlabel label
    "\label":
.endm
