/* memclr/sceDmaGetEnv ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    unsigned char sts, std, mfd, rcycle;
    unsigned short express, notify;
    unsigned short sqwc, tqwc;
    unsigned int rbor, rbsr;
} sceDmaEnv;
extern sceDmaEnv sceDmaCurrentEnv;

sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env)
{
    *env = sceDmaCurrentEnv;
    return env;
}
