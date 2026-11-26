extern char *strcpy(char *, const char *);
extern unsigned char D_003C0428;
extern char *ReqStateStr[];

void scePadReqIntToStr(int code, char *buf) {
    if ((unsigned int)code < 4) {
        strcpy(buf, ReqStateStr[code]);
        return;
    }
    *(unsigned char *)buf = D_003C0428;
}
