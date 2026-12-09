/* scegsswapdbuffdc/sceGsSwapDBuffDc ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int d[10]; } sceGsDispEnv;
typedef struct { sceGsDispEnv disp[2]; char draw0[0x170]; char draw1[0x170]; } sceGsDBuffDc;
int sceGsPutDispEnv(void *); int sceGsPutDrawEnv(void*);
int sceGsSwapDBuffDc(sceGsDBuffDc *db, int id)
{
    int ret;

    id &= 1;
    sceGsPutDispEnv(&db->disp[id]);
    if (id)
        ret = sceGsPutDrawEnv(db->draw1);
    else
        ret = sceGsPutDrawEnv(db->draw0);
    return ret;
}
