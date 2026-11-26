unsigned int sceSifGetReg(int);

int sceSifIsAliveIop(void) {
    int ret = sceSifGetReg(4) & 0x10000;
    return ret != 0;
}
