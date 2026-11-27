/* P153: running the game from a host program. main() calls port_guest_main(), the guest's main 0x1450E0 (matched
   C), which initialises, then loops over frames forever; the program leaves it by exit() from one of the hooks it
   defines. game/guest_main.c calls them around flInitialize and flFlip. */
#ifndef PORT_GUEST_MAIN_H
#define PORT_GUEST_MAIN_H

void port_guest_main(void);

/* flib is initialised; no game code has run yet */
void port_on_guest_init(void);
/* the frame's work is done; flFlip is about to present and wait for the 60 Hz tick */
void port_on_flip(void);
/* the tick has passed and the game is about to read the pads: a scripted pad is set here */
void port_on_input(void);
/* the frame is complete, pads read; the next one starts on return */
void port_on_frame(void);

#endif
