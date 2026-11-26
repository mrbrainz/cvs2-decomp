typedef int Sint32;
typedef unsigned int size_t;

extern const char D_003F18D8[];
int memcmp(const void *s1, const void *s2, size_t n);

Sint32 ADXB_CheckSpsd(void *buf) {
    return memcmp(buf, D_003F18D8, 4) == 0;
}
