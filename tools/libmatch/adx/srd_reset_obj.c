typedef unsigned int size_t;

void *memset(void *s, int c, size_t n);

extern char * volatile srd_build;
extern char srd_obj[];

void srd_reset_obj(void) {
    (void)srd_build;
    memset(srd_obj, 0, 0x28);
}
