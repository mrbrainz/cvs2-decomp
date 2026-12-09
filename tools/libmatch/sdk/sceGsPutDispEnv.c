/* scegsputdispenv/sceGsPutDispEnv ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned long u_long;
typedef struct {
    short inter;
    short omode;
    short ffmode;
    short version;
    void (*cb)(int);
    int id;
} GsGParam;
GsGParam *sceGsGetGParam(void);
typedef struct {
    u_long pmode;
    u_long smode2;
    u_long dispfb;
    u_long display;
    u_long bgcolor;
} GsDispEnv;
#define GS_PMODE ((volatile u_long *)0x12000000)
#define GS_SMODE2 ((volatile u_long *)0x12000020)
#define GS_DISPFB1 ((volatile u_long *)0x12000070)
#define GS_DISPLAY1 ((volatile u_long *)0x12000080)
#define GS_DISPFB2 ((volatile u_long *)0x12000090)
#define GS_DISPLAY2 ((volatile u_long *)0x120000A0)
#define GS_EXTWRITE ((volatile u_long *)0x120000C0)
#define GS_BGCOLOR ((volatile u_long *)0x120000E0)

void sceGsPutDispEnv(GsDispEnv *disp)
{
    if (sceGsGetGParam()->version == 1) {
        *GS_PMODE = disp->pmode;
        *GS_DISPFB1 = disp->dispfb;
        *GS_DISPLAY1 = disp->display;
        *GS_EXTWRITE = disp->bgcolor;
    } else {
        *GS_PMODE = disp->pmode;
        *GS_SMODE2 = disp->smode2;
        *GS_DISPFB2 = disp->dispfb;
        *GS_DISPLAY2 = disp->display;
        *GS_BGCOLOR = disp->bgcolor;
    }
}
