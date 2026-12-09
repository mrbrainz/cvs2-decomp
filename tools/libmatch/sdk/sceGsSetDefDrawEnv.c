/* scegssetdefdrawenv/sceGsSetDefDrawEnv ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned long u_long;
typedef struct {
    u_long flag : 1;
    u_long pad : 63;
} GsFlag;
typedef struct {
    u_long frame, frameaddr;
    u_long zbuf, zbufaddr;
    u_long xyoffset, xyoffsetaddr;
    u_long scissor, scissoraddr;
    GsFlag prmodecont;
    u_long prmodecontaddr;
    GsFlag colclamp;
    u_long colclampaddr;
    GsFlag dthe;
    u_long dtheaddr;
    u_long test, testaddr;
} GsDrawEnv;
#define SET_FRAME(fbp, fbw, psm, fbmsk) \
    ((u_long)(fbp) | ((u_long)(fbw) << 16) | ((u_long)(psm) << 24) | ((u_long)(fbmsk) << 32))
#define SET_ZBUF(zbp, psm, zmsk) ((u_long)(zbp) | ((u_long)(psm) << 24) | ((u_long)(zmsk) << 32))
#define SET_XYOFFSET(ofx, ofy) ((u_long)(ofx) | ((u_long)(ofy) << 32))
#define SET_SCISSOR(x0, x1, y0, y1) ((u_long)(x0) | ((u_long)(x1) << 16) | ((u_long)(y0) << 32) | ((u_long)(y1) << 48))
#define SET_TEST(zte, ztst) (((u_long)(zte) << 16) | ((u_long)(ztst) << 17))
short sceGszbufaddr(short psm, short w, short h);

int sceGsSetDefDrawEnv(GsDrawEnv *draw, short psm, short w, short h, short ztest, short zpsm)
{
    draw->frameaddr = 0x4C;
    draw->frame = SET_FRAME(0, ((w + 63) >> 6) & 0x3F, psm & 0xF, 0);
    draw->zbufaddr = 0x4E;
    if (ztest == 0)
        draw->zbuf = SET_ZBUF(sceGszbufaddr(psm, w, h), zpsm & 0xF, 1);
    else
        draw->zbuf = SET_ZBUF(sceGszbufaddr(psm, w, h), zpsm & 0xF, 0);
    draw->xyoffsetaddr = 0x18;
    draw->xyoffset = SET_XYOFFSET((2048L - (w >> 1)) << 4, (2048L - (h >> 1)) << 4);
    draw->scissoraddr = 0x40;
    draw->scissor = SET_SCISSOR(0, w - 1, 0, h - 1);
    draw->prmodecontaddr = 0x1A;
    draw->prmodecont.flag = 1;
    draw->colclampaddr = 0x46;
    draw->colclamp.flag = 1;
    draw->dtheaddr = 0x45;
    if (psm & 2)
        draw->dthe.flag = 1;
    else
        draw->dthe.flag = 0;
    draw->testaddr = 0x47;
    if (ztest)
        draw->test = SET_TEST(1, ztest & 3);
    else
        draw->test = SET_TEST(1, 1);
    __asm__("sync.l");
    return 8;
}
