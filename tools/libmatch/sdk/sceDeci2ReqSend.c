/* scedeci2open/sceDeci2ReqSend ee-gcc2.9-991111 -O2 -G0 */
extern int Deci2Call(int call, unsigned int *args);

int sceDeci2ReqSend(int s, char dest)
{
    unsigned int args[4];

    args[0] = s;
    args[1] = dest;
    return Deci2Call(3, args);
}
