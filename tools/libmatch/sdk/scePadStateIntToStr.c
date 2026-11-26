extern char *strcpy(char *, const char *);
extern unsigned char D_003C0428;
extern char *PadStateStr[];

void scePadStateIntToStr(int code, char *buf) {
    if ((unsigned int)code < 8) {
        strcpy(buf, PadStateStr[code]);
        return;
    }
    *(unsigned char *)buf = D_003C0428;
}
