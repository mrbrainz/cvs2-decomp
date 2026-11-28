/* P153: the host's side of the guest main loop (include/port_guest_main.h). */
#include <stdlib.h>
#include "port_guest_main.h"

extern int (*plmalloc)(int); /* the allocator pointers the retail flInitialize sets (asm-side data) */
extern void (*plfree)(void *);

int flInitialize(void);
int flFlip(int mode);
void *flAllocMemory(int size);
int mlPADInitialize(void);

/* guest: flInitialize(0x280, 0x1E0), repeated until non-zero. What the retail function also sets up and the host
   shim does not is done here. */
int port_flInitialize(int width, int height) {
    (void)width;
    (void)height;
    if (!flInitialize()) return 0;
    mlPADInitialize();
    plmalloc = (int (*)(int))flAllocMemory;
    plfree = free;
    port_on_guest_init();
    return 1;
}

/* The retail flFlip (0x1358F8) reads no pad: the game does, once a frame, in CS_IORead (mlPADGetALL). A second
   read here copied sw into old before the game ran, so it never saw a press as new (trg); P158. port_on_input
   sets the host pad state the next CS_IORead reads, as the probe's pad_on_flip does after a flip. */
int port_flFlip(int mode) {
    int result;
    port_on_flip();
    result = flFlip(mode);
    port_on_input();
    port_on_frame();
    return result;
}
