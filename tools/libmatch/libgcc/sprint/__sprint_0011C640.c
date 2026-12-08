typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
struct sprint_uio { void *uio_iov; s32 uio_iovcnt; s32 uio_resid; };
s32 __sfvwrite(void *, struct sprint_uio *);

s32 __sprint_0011C640(void *fp, struct sprint_uio *uio) {
    s32 err;

    if (uio->uio_resid == 0) {
        uio->uio_iovcnt = 0;
        return 0;
    }
    err = __sfvwrite(fp, uio);
    uio->uio_resid = 0;
    uio->uio_iovcnt = 0;
    return err;
}
