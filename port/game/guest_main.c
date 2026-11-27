/* P153: the host's side of the guest main loop (include/port_guest_main.h). */
#include <stdlib.h>
#include "port_guest_main.h"

extern int (*plmalloc)(int); /* the allocator pointers the retail flInitialize sets (asm-side data) */
extern void (*plfree)(void *);

int flInitialize(void);
int flFlip(int mode);
void *flAllocMemory(int size);
int mlPADInitialize(void);
void mlPADGetALL(void);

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

/* guest: flFlip also reads the pads */
int port_flFlip(int mode) {
    int result;
    port_on_flip();
    result = flFlip(mode);
    port_on_input();
    mlPADGetALL();
    port_on_frame();
    return result;
}
