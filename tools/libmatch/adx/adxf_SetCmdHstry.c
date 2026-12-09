/* adxf_2EE5E8/adxf_SetCmdHstry ee-gcc2.9-991111 -O2 -G0 */
typedef struct { signed char cmd, fg; unsigned short ncall; int prm[3]; } HSTRY;
extern HSTRY adxf_cmd_hstry[256];
extern unsigned short adxf_cmd_ncall[16];
extern int adxf_hstry_no;

void adxf_SetCmdHstry(int cmd, int fg, int a, int b, int c) {
    HSTRY *h;

    adxf_hstry_no %= 256;
    h = &adxf_cmd_hstry[adxf_hstry_no];
    if (fg == 0) adxf_cmd_ncall[cmd]++;
    adxf_hstry_no++;
    h->cmd = cmd;
    h->fg = fg;
    h->ncall = adxf_cmd_ncall[cmd];
    h->prm[0] = a;
    h->prm[1] = b;
    h->prm[2] = c;
}
