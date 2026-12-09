/* lf/sceSifSetIopAddr ee-gcc2.9-991111 -O2 -G0 */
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
int sceSifSetIopAddr(unsigned int addr, void *data, int type) {
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    D_003F66C0.iop.addr = addr;
    D_003F66C0.iop.type = type;
    if (type == 0) {
        D_003F66C0.iop.data.b = (*(IopData *)data).b;
    } else if (type == 1) {
        D_003F66C0.iop.data.h = (*(IopData *)data).h;
    } else if (type == 2) {
        D_003F66C0.iop.data.w = (*(IopData *)data).w;
    } else {
        return 0xFFFEFFFE;
    }
    if (sceSifCallRpc(&D_003F68C0, 2, 0, &D_003F66C0, 0x20, &D_003F66C0, 0x10, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return 0;
}
