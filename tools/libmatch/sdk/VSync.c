/* sceresetttyinit/VSync ee-gcc2.9-991111+as2.96 -O2 -G0 */
int VSync(void)
{
    volatile int *stat = (volatile int *)0x1000F000;

    *stat = 4;
    while ((*stat & 4) == 0)
        ;
    *stat = 4;
}
