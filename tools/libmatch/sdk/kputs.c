/* scedeci2open/kputs ee-gcc2.9-991111 -O2 -G0 */
extern int Deci2Call(int call, unsigned int *args);

int kputs(char *s)
{
    unsigned int args[4];

    args[0] = (unsigned int)s;
    return Deci2Call(16, args);
}
