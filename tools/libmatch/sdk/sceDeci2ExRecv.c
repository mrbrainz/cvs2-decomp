/* scedeci2open/sceDeci2ExRecv ee-gcc2.9-991111 -O2 -G0 */
extern int Deci2Call(int call, unsigned int *args);

int sceDeci2ExRecv(int s, void *buf, unsigned short len)
{
    unsigned int args[4];

    args[0] = s;
    args[1] = (unsigned int)buf;
    args[2] = len;
    return Deci2Call(-5, args);
}
