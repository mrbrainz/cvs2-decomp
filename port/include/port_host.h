#ifndef PORT_HOST_H
#define PORT_HOST_H
/* Host-side services behind the real (non-stub) shims. */

/* time */
int port_wait_vsync(void);
unsigned port_vsync_count(void);
int port_fixed_clock(unsigned *usec);   /* P194 test aid PORT_FIXED_CLOCK=1: microseconds counted by vsync */

/* pad: PS2 DualShock2 button bits, active-high (SELECT=0x1 ... SQUARE=0x8000). */
void port_pad_poll(void);
unsigned port_pad_buttons(int port);
int port_pad_quit_requested(void);   /* window closed or Escape held (interactive runs) */
void port_pad_analog(int port, unsigned char out[4]); /* rx, ry, lx, ly (0x80 = centre) */
void port_pad_set_keys(int port, unsigned buttons);   /* test/override hook */

/* paths: PORT_DISC_DIR (default "disc/PS2"), PORT_SAVE_DIR (default "save") */
const char *port_disc_dir(void);
const char *port_save_dir(void);

/* flib memory: (re)create the flFMS frame heap (default 0x1700000 on first use); pick the TmpBuff
   flushed by flPS2SystemTmpBuffFlush (flFlip's job on the PS2). */
void port_mem_init(unsigned size);
void port_tmpbuff_select(int index);
#endif
