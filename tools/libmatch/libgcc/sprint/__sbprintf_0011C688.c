typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
struct sb_FILE {
    u8 *_p; s32 _r; s32 _w; u16 _flags; s16 _file;
    u8 *_bf_base; s32 _bf_size; s32 _lbfsize; void *_cookie;
    void *_read; void *_write; void *_seek; void *_close;
    s32 pad[9]; void *_data;
};
s32 fflush(struct sb_FILE *);
s32 vfprintf(struct sb_FILE *, const char *, void *);

s32 __sbprintf_0011C688(struct sb_FILE *fp, const char *fmt, void *ap) {
    s32 ret;
    struct sb_FILE fake;
    u8 buf[0x400];

    fake._data = fp->_data;
    fake._flags = fp->_flags & ~2;
    fake._file = fp->_file;
    fake._cookie = fp->_cookie;
    fake._write = fp->_write;
    fake._bf_base = fake._p = buf;
    fake._bf_size = fake._w = sizeof(buf);
    fake._lbfsize = 0;
    ret = vfprintf(&fake, fmt, ap);
    if (ret >= 0 && fflush(&fake))
        ret = -1;
    if (fake._flags & 0x40)
        fp->_flags |= 0x40;
    return ret;
}
