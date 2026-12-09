/* lf/_sceSifLoadElfPart ee-gcc2.9-991111 -O2 -G0 */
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
int _sceSifLoadElfPart(const char *name, const char *sec, int *data, int fno) {
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    strncpy(D_003F66C0.mod.name, name, 0xFC);
    D_003F66C0.mod.name[0xFB] = 0;
    strncpy(D_003F66C0.mod.args, sec, 0xFC);
    D_003F66C0.mod.args[0xFB] = 0;
    if (sceSifCallRpc(&D_003F68C0, fno, 0, &D_003F66C0, 0x200, &D_003F66C0, 0x10, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    if (D_003F66C0.ret.result == 0) {
        return 0xFFFEFFFD;
    }
    data[0] = D_003F66C0.ret.result;
    data[1] = D_003F66C0.ret.modres;
    return 0;
}
