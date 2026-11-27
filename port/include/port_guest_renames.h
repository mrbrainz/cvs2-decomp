/* P153: forced into the one TU that holds the guest's main (src/flcreatetexturefrommemory.c), so a host program
   can own main() and stand between the guest's frame loop and flFlip / flInitialize (game/guest_main.c). */
#define main port_guest_main
#define flInitialize port_flInitialize
#define flFlip port_flFlip
