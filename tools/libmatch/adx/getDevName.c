/* cvfscallusrerrfn/getDevName ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef unsigned int u32;
extern u32 strlen(const char *s);
extern void *memcpy(void *d, const void *s, u32 n);
extern void toUpperStr(char *s);
void getDevName(char *dev, char *fname, char *path)
{
    s32 i;
    s32 j;

    if (path != 0) {
        for (i = 0; i < 0x129 && path[i] != ':' && path[i] != 0; i++) {
            dev[i] = path[i];
        }
        if (path[i] == 0) {
            dev[i] = 0;
            memcpy(fname, dev, strlen(dev) + 1);
            dev[0] = 0;
        } else {
            dev[i] = 0;
            i++;
            if (i == 2) {
                dev[0] = 0;
                i = 0;
            }
            for (j = i; j < 0x129 && path[j] != 0; j++) {
                fname[j - i] = path[j];
            }
            fname[j - i] = 0;
            toUpperStr(dev);
        }
    }
}
