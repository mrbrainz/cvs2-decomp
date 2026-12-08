/* Host body for the native slice (port/Makefile SLICE_DM_OBJS, the only build that links this file). The bodies for
   src/dm.c asm holes that lived here are gone: every one is matched C in src/dm.c, which the slice links. */
#include "common.h"

/* get_2d_pan (src/rank.c) is real C but is not linked into this slice, and its callers in src/pl_2BD270.c
   (pl_oricom_sd, pl_n_stock_sd, pl_k_stock_sd) call it with no argument (m2c lost the live a0), so the real body
   would read an undefined pointer. Slice-only host body: the on-screen centre (0xC0 of 0..0x17F). Pan only feeds
   the sound request and is not observed here. Weak: unused once a build links rank.c. */
__attribute__((weak)) s32 get_2d_pan(void) { return 0xC0; }
