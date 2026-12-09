/* sceresetttyinit/read ee-gcc2.9-991111 -O2 -G0 */
int sceTtyInit(void);
int sceTtyRead(char *, int);
extern int ttyinit;

int read(int fd, char *buf, int len)
{
    if (fd == 0) {
        if (ttyinit == 0) {
            if (sceTtyInit() == 0)
                return -1;
            ttyinit = 1;
        }
        return sceTtyRead(buf, len);
    }
    return -1;
}
