typedef struct {
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
} sceCdRMode;

extern sceCdRMode dvg_ci_cdrmode;
extern int dvg_ci_rdmode;

void dvCiSetRdMode(int nrtry, int speed, int dtype, int rdmode) {
    dvg_ci_cdrmode.trycount = nrtry;
    dvg_ci_cdrmode.spindlctrl = speed;
    dvg_ci_cdrmode.datapattern = dtype;
    dvg_ci_rdmode = rdmode;
}
