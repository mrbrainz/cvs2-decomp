/* dvci_2F9568/dvci_alloc ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    unsigned int lsn;
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} sceCdlFILE;
typedef struct {
    signed char used;
    signed char cached;
    signed char stat;
    signed char pad3;
    int fsize;
    int fsct;
    int unkC;
    int unk10;
    int unk14;
    sceCdlFILE fp;
    int unk3C;
} DVCI_OBJ;
typedef DVCI_OBJ *DVCI;
extern DVCI_OBJ dvg_ci_obj[40];

DVCI dvci_alloc(void)
{
    DVCI ret = 0;
    int i;

    for (i = 0; i < 40; i++) {
        if (dvg_ci_obj[i].used == 0)
            ret = &dvg_ci_obj[i];
    }
    return ret;
}
