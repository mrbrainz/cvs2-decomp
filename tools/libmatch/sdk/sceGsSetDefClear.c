/* scegssetdefclear/sceGsSetDefClear ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned long u_long;
typedef struct {
    u_long testa, testaaddr;
    u_long prim, primaddr;
    u_long rgbaq, rgbaqaddr;
    u_long xyz2a, xyz2aaddr;
    u_long xyz2b, xyz2baddr;
    u_long testb, testbaddr;
} GsClear;
#define SET_RGBAQ(r, g, b, a, q) \
    ((u_long)(r) | ((u_long)(g) << 8) | ((u_long)(b) << 16) | ((u_long)(a) << 24) | ((u_long)(q) << 32))
#define SET_XYZ(x, y, z) ((u_long)(x) | ((u_long)(y) << 16) | ((u_long)(z) << 32))
#define SET_TEST(zte, ztst) (((u_long)(zte) << 16) | ((u_long)(ztst) << 17))

int sceGsSetDefClear(GsClear *cp, short ztest, short x, short y, short w, short h,
                     unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned int z)
{
    cp->testaaddr = 0x47;
    cp->testa = SET_TEST(1, 1);
    cp->primaddr = 0;
    cp->prim = 6;
    cp->rgbaqaddr = 1;
    cp->rgbaq = SET_RGBAQ(r, g, b, a, 0x3F800000);
    cp->xyz2aaddr = 5;
    cp->xyz2a = SET_XYZ(x << 4, y << 4, z);
    cp->xyz2baddr = 5;
    cp->xyz2b = SET_XYZ((x + w) << 4, (y + h) << 4, z);
    cp->testbaddr = 0x47;
    if (ztest)
        cp->testb = SET_TEST(1, ztest & 3);
    else
        cp->testb = SET_TEST(1, 1);
    __asm__("sync.l");
    return 6;
}
