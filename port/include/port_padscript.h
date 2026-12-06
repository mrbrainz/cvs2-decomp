/* P209: the pad script syntax PORT_BOOT_PAD reads (port/shims/host_padscript.c), shared by the boot program's replay
   (port/tools/boot_slice.c) and the native host's recorder (port/tools/wasm_host_pad.c, PORT_PAD_RECORD).

   "flip:mask:frames[:port],..." (the recomp probe's CVS2_PROBE_PAD syntax): from flip `flip` (numbered from 1) for
   `frames` flips, raw PS2 pad bits `mask` (hex) are held on `port` (0 or 1), or on both pads without a port.
   Overlapping entries OR together. */
#ifndef PORT_PADSCRIPT_H
#define PORT_PADSCRIPT_H
#include <stddef.h>
#include <stdio.h>

/* The buttons the script holds on each pad at `flip`. */
void port_pad_script_held(const char *script, unsigned flip, unsigned held[2]);

/* A run of flips from `flip` until the next run's flip (or the end) with both pads' buttons. */
typedef struct PortPadRun { unsigned flip, buttons[2]; } PortPadRun;

/* Writes runs (in flip order) as a script ending before end_flip; returns the number of entries written. */
size_t port_pad_script_write(FILE *f, const PortPadRun *runs, size_t n, unsigned end_flip);
#endif
