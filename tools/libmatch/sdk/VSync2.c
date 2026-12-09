/* sceresetttyinit/VSync2 ee-gcc2.9-991111 -O2 -G0 */
void SetVSyncFlag(int *, long *);
long VSync2(void)
{
    volatile int flag;
    volatile long csr;
    volatile int *stat;

    flag = 0; SetVSyncFlag((int *)&flag, (long *)&csr); stat = (volatile int *)0x1000F000; *stat = 4; while (!(*stat & 4) && !flag) ; *stat = 4;
    return csr;
}
