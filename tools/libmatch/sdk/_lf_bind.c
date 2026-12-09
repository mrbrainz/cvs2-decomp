/* lf/_lf_bind ee-gcc2.9-991111 -O2 -G0 */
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
extern char D_003F68E8[4];
extern int _bind_check;
int sceSifBindRpc(ClientData *, unsigned int, unsigned int);
int _lf_bind(void) {
    int i;

    if (_bind_check < 0) {
        while (1) {
            if (sceSifBindRpc(&D_003F68C0, 0x80000006, 0) < 0) {
                return -1;
            }
            if (D_003F68C0.serve != 0) {
                _bind_check = 0;
                if (sceSifCallRpc(&D_003F68C0, 0xFF, 0, 0, 0, &D_003F66C0, 4, 0, 0) < 0) {
                    return 0xFFFEFFFF;
                }
                memcpy(D_003F68E8, (char *)&D_003F66C0, 4);
                return 0;
            }
            i = 0x100000;
            while (i--) {
            }
        }
    }
    return 0;
}
