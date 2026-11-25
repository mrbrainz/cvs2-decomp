#ifndef PORT_ISO_H
#define PORT_ISO_H
/* P97: read game data straight from the user's ISO 9660 disc image (2048-byte sectors), no extraction.
   Image mode is on when PORT_DISC_IMAGE names the image. Disc paths inside it are spelled "iso:/<path>"
   ("iso:/PS2/AFS00.AFS"); port_disc_dir() then defaults to "iso:/PS2". Nothing is copied out of the image. */
#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_ISO_SECTOR 2048
#define PORT_ISO_PREFIX "iso:/"

/* Look `path` up in the image: '/' or '\\' separators, case-insensitive, ";1" and leading "cdrom0:" ignored,
   "." and ".." resolved. 0 (and the lsn and size outputs) on success; -1 no such file (or a directory), -2 not an ISO 9660 image
   (or unreadable). */
int port_iso_find(const char *image, const char *path, uint32_t *lsn, uint32_t *size);

/* PORT_DISC_IMAGE, or 0 when the disc is an extracted folder. */
const char *port_disc_image(void);

/* Open a disc file for reading. "iso:/<path>" opens the image positioned nowhere and returns the file's byte
   offset in *base and length in *size; any other path is a host file (*base 0, *size its length). 0 on failure. */
FILE *port_disc_fopen(const char *path, int64_t *base, int64_t *size);

#ifdef __cplusplus
}
#endif
#endif
