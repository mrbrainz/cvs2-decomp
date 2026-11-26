/* srd/SRD_WaitComplete — ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int dev; int stat; } SrdObj;
extern SrdObj srd_obj;
void srd_wait_dvd(void);
void srd_wait_hst(void);
void SRD_WaitComplete(void) {
    if (srd_obj.dev == 1) srd_wait_dvd();
    if (srd_obj.dev == 2) srd_wait_hst();
    srd_obj.stat = 3;
}
