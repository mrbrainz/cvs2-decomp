/* Force-included (-include) into every game TU on the host build.
   Keeps src/ untouched: INCLUDE_ASM bodies drop out (empty macro from include/include_asm.h),
   so only matched C is compiled; anything still in asm shows up as an undefined symbol. */
#ifndef HOST_COMPAT_H
#define HOST_COMPAT_H
/* PS2 ints/pointers are 32-bit; game structs embed pointers as s32/u32. This build only
   checks the link surface. A runnable port needs a 32-bit address space or pointer fixups. */
#endif
