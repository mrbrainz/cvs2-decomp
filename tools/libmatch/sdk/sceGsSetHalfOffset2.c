/* scegssethalfoffset2/sceGsSetHalfOffset2 ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned long u_long __attribute__((mode(DI)));
typedef long long_t __attribute__((mode(DI)));
typedef struct { u_long SCAX0:11, p0:5, SCAX1:11, p1:5, SCAY0:11, p2:5, SCAY1:11, p3:5; } sceGsScissor;
typedef struct { u_long a[4]; u_long xyoffset1; u_long t; sceGsScissor scissor1; } sceGsDrawEnv1;
void sceGsSetHalfOffset2(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff)
{
    u_long ofx, ofy;
    ofy = ((long_t)centery - ((u_long)(int)(draw->scissor1.SCAY1 + 1) >> 1)) << 4;
    ofx = ((long_t)centerx - ((u_long)(int)(draw->scissor1.SCAX1 + 1) >> 1)) << 4;
    if (halfoff) draw->xyoffset1 = ofx | ((ofy + 8) << 32);
    else draw->xyoffset1 = ofx | (ofy << 32);
}
