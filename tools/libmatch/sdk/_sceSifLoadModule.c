/* lf/_sceSifLoadModule ee-gcc2.9-991111 -O2 -G0 */
typedef union {
    unsigned char b;
    unsigned short h;
    unsigned int w;
} IopData;
typedef union {
    struct { int id; int size; char name[0xFC]; char args[0xFC]; } mod;
    struct { int result; int modres; } ret;
    struct { unsigned int addr; int type; IopData data; } iop;
    IopData data;
} LfPacket;
typedef struct { int pad[9]; void *serve; } ClientData;
extern LfPacket D_003F66C0;
extern ClientData D_003F68C0;
int _lf_bind(void);
int _lf_version(void);
char *strncpy(char *, const char *, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int sceSifCallRpc(ClientData *, unsigned int, unsigned int, void *, int, void *, int, void (*)(void *), void *);
int _sceSifLoadModule(const char *name, int size, const char *args, int *result, int fno) {
    int ret;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    strncpy(D_003F66C0.mod.name, name, 0xFC);
    D_003F66C0.mod.name[0xFB] = 0;
    if (args != 0) {
        if (size > 0xFC) {
            memcpy(D_003F66C0.mod.args, args, 0xFC);
            D_003F66C0.mod.id = 0xFC;
        } else {
            memcpy(D_003F66C0.mod.args, args, size);
            D_003F66C0.mod.id = size;
        }
    } else {
        D_003F66C0.mod.args[0] = 0;
        D_003F66C0.mod.id = 0;
    }
    if (sceSifCallRpc(&D_003F68C0, fno, 0, &D_003F66C0, 0x200, &D_003F66C0, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    ret = D_003F66C0.ret.result;
    *result = D_003F66C0.ret.modres;
    return ret;
}
