/* scedeci2open/sceDeci2Open ee-gcc2.9-991111 -O2 -G0 */
extern int Deci2Call(int call, unsigned int *args);

extern char D_003F3210[];

int sceDeci2Open(unsigned short protocol, void *opt, void (*handler)(int event, int param, void *opt))
{
    unsigned int args[4];

    args[0] = protocol;
    args[1] = (unsigned int)opt;
    args[2] = (unsigned int)handler;
    args[3] = (unsigned int)D_003F3210 | 0x20000000;
    return Deci2Call(1, args);
}
