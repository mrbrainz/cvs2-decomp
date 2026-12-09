/* srd/SRD_Break ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int dev; int stat; int f8; int fC; int f10; int f14; int f18; int f1C; int f20; int err; } SrdObj;
extern SrdObj srd_obj;
void srd_reset_obj(void);
int printf(const char *, ...);
int sceCdBreak(void);
int sceCdSync(int);
void SRD_WaitComplete(void);
void SRD_Break(void) {
    if (srd_obj.stat == 1) {
        srd_reset_obj();
    }
    if (srd_obj.stat == 2) {
        if (srd_obj.dev == 1) {
            if (sceCdBreak() == 0) {
                sceCdSync(0);
            }
        }
        if (srd_obj.dev == 2) {
            SRD_WaitComplete();
        }
    }
    srd_obj.stat = 0;
}
