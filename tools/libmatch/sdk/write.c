/* sceresetttyinit/write ee-gcc2.9-991111 -O2 -G0 */
int sceTtyInit(void);
int sceTtyWrite(const char *, int);
extern int ttyinit;

int write(int fd, const char *buf, int len)
{
    if (fd == 1 || fd == 2) {
        if (ttyinit == 0) {
            if (sceTtyInit() == 0)
                return -1;
            ttyinit = 1;
        }
        return sceTtyWrite(buf, len);
    }
    return -1;
}
