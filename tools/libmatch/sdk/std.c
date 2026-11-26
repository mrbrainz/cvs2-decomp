typedef struct {
    unsigned char *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    unsigned char *_bf_base;
    int _bf_size;
    int _lbfsize;
    void *_cookie;
    int (*_read)();
    int (*_write)();
    int (*_seek)();
    int (*_close)();
    char _pad[0x24];
    void *_data;
} FILE_t;

extern int __sread();
extern int __swrite();
extern int __sseek();
extern int __sclose();

void std(FILE_t *ptr, int flags, int file, void *data) {
    ptr->_p = 0;
    ptr->_r = 0;
    ptr->_w = 0;
    ptr->_flags = flags;
    ptr->_file = file;
    ptr->_bf_base = 0;
    ptr->_lbfsize = 0;
    ptr->_cookie = (void *)ptr;
    ptr->_read = __sread;
    ptr->_write = __swrite;
    ptr->_seek = __sseek;
    ptr->_close = __sclose;
    ptr->_data = data;
}
