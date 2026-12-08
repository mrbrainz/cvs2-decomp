/* File I/O: CRI ADXF over the disc's AFS archives, sceOpen/... to host files, sceMc* to a save dir. */
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#ifdef PORT_HAVE_SDL
#include <SDL3/SDL.h>
#endif
#include "port_host.h"
#include "port_os.h"
#ifdef _WIN32
#include <io.h>
#define fsync _commit
#endif
#include "port_plugin.h"
#include "port_gameplay.h"
#include "port_iso.h"
#ifdef __PSP__
#include "psp_disc.h"
#include "psp_disc_io.h"
#endif

/* P97: with PORT_DISC_IMAGE set the default disc dir is the image's PS2 folder (port_iso.h). */
const char *port_disc_dir(void) {
    const char *e = getenv("PORT_DISC_DIR");
    return e && *e ? e : port_disc_image() ? PORT_ISO_PREFIX "PS2" : "disc/PS2";
}
/* Save dir: PORT_SAVE_DIR wins; an existing ./save (legacy) or ./portable.txt keeps saves local; otherwise the
 * per-user dir from SDL_GetPrefPath when built with SDL (sm64ex / Zelda64Recomp pattern, P29); else ./save. */
const char *port_save_dir(void) {
    static char dir[1024];
    const char *e = getenv("PORT_SAVE_DIR");
    struct stat st;
    if (e && *e) return e;
    if (dir[0]) return dir;
    snprintf(dir, sizeof dir, "save");
    if (stat("save", &st) == 0 || stat("portable.txt", &st) == 0) return dir;
#ifdef PORT_HAVE_SDL
    { char *pref = SDL_GetPrefPath("", "cvs2"); size_t n;
      if (pref) {
          snprintf(dir, sizeof dir, "%s", pref); SDL_free(pref);
          for (n = strlen(dir); n > 1 && (dir[n - 1] == '/' || dir[n - 1] == '\\'); ) dir[--n] = 0;
          for (n = 0; dir[n]; n++) if (dir[n] == '\\') dir[n] = '/';
      } }
#endif
    return dir;
}

/* "cdrom0:\DIR\FILE.EXT;1" / "host0:x" / "\x" -> host path (disc paths are relative to the disc dir). */
static void map_path(const char *in, char *out, size_t n) {
    const char *p = in, *base = port_disc_dir();
    char *q;
    if (!strncmp(p, "host0:", 6) || !strncmp(p, "host:", 5)) { snprintf(out, n, "%s", strchr(p, ':') + 1); return; }
    if (!strncmp(p, "cdrom0:", 7) || !strncmp(p, "cdrom:", 6)) p = strchr(p, ':') + 1;
    while (*p == '\\' || *p == '/') p++;
    snprintf(out, n, "%s/%s", base, p);
    for (q = out + strlen(base); *q; q++) if (*q == '\\') *q = '/';
    if ((q = strrchr(out, ';')) != 0) *q = 0;
}

/* ---- CRI ADXF ---- */
#define ADXF_SCT 2048
enum { ADXF_STAT_STOP = 1, ADXF_STAT_READING = 2, ADXF_STAT_READEND = 3, ADXF_STAT_ERROR = 4 };
#define ADXF_MAX 16
#define ADXF_PT_MAX 16

typedef struct { FILE *fp; int64_t base, size, pos; volatile int stat; int used; } HostAdxf;
static HostAdxf adxf[ADXF_MAX];
static char pt_name[ADXF_PT_MAX][256];

static HostAdxf *adxf_new(FILE *fp, int64_t base, int64_t size) {
    int i;
    for (i = 0; i < ADXF_MAX; i++)
        if (!adxf[i].used) {
            adxf[i].fp = fp; adxf[i].base = base; adxf[i].size = size; adxf[i].pos = 0;
            adxf[i].stat = ADXF_STAT_STOP; adxf[i].used = 1;
            return &adxf[i];
        }
    if (fp) fclose(fp);
    return 0;
}

void *ADXF_Open(const char *fname, void *atr) {
    char path[512]; FILE *fp; int64_t base, size;
    const char *resolved;
    (void)atr;
    map_path(fname, path, sizeof path);
    resolved = port_plugin_dispatch_file_open(path);
    if (!(fp = port_disc_fopen(resolved, &base, &size))) return 0;
    return adxf_new(fp, base, size);
}

/* Partition ptid -> AFS file. Default AFS<ptid>.AFS; ADXF_LoadPartitionNw rebinds it. */
static void pt_path(int ptid, char *out, size_t n) {
    if (ptid >= 0 && ptid < ADXF_PT_MAX && pt_name[ptid][0]) map_path(pt_name[ptid], out, n);
    else snprintf(out, n, "%s/AFS%02d.AFS", port_disc_dir(), ptid);
}

int ADXF_LoadPartitionNw(int ptid, const char *fname, void *ptinfo, void *nfile) {
    (void)ptinfo; (void)nfile;
    if (ptid < 0 || ptid >= ADXF_PT_MAX) return -1;
    snprintf(pt_name[ptid], sizeof pt_name[ptid], "%s", fname);
    return 0;
}
int ADXF_GetPtStat(int ptid) { (void)ptid; return ADXF_STAT_READEND; }

/* AFS header (tools/afs.py): "AFS\0", u32 count, count x (u32 offset, u32 size), little-endian. */
static uint32_t le32(const unsigned char *b) { return (uint32_t)b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24; }

void *ADXF_OpenAfs(int ptid, int fid) {
    char path[512]; unsigned char h[8]; FILE *fp; int64_t base, size;
    const char *resolved;
    if (port_gameplay_afs_path(ptid, fid, path, sizeof path)) {  /* P147: entry replaced by a gameplay plugin */
        if (!(fp = fopen(path, "rb"))) { fprintf(stderr, "ADXF_OpenAfs: AFS%02d #%d: %s missing\n", ptid, fid, path); return 0; }
        if (port_fseek64(fp, 0, SEEK_END) || (size = port_ftell64(fp)) < 0) { fclose(fp); return 0; }
        return adxf_new(fp, 0, size);
    }
    pt_path(ptid, path, sizeof path);
    resolved = port_plugin_dispatch_file_open(path);
#ifdef __PSP__
    { uint64_t b; uint32_t n;   /* from the open disc image: opening it again took 35 ms (P180) */
      if (!psp_disc_afs_entry(resolved, fid, &b, &n)) return adxf_new(0, (int64_t)b, n); }
#endif
    if (!(fp = port_disc_fopen(resolved, &base, &size))) return 0;  /* base: the AFS file's offset in an image */
    (void)size;
    if (port_fseek64(fp, base, SEEK_SET) || fread(h, 1, 8, fp) != 8 || memcmp(h, "AFS", 4) || fid < 0 ||
        (uint32_t)fid >= le32(h + 4)) goto bad;
    if (port_fseek64(fp, base + 8 + 8LL * fid, SEEK_SET) || fread(h, 1, 8, fp) != 8) goto bad;
    return adxf_new(fp, base + (int64_t)le32(h), (int64_t)le32(h + 4));
bad:
    fclose(fp);
    return 0;
}

#ifdef __PSP__
/* P180: an image read runs on the loader thread and the game polls GetStat, as
 * on the PS2. Pad scripts and state hashes need loads of a fixed length: they
 * read at once (ASYNC_LOAD=0/1 in env.txt overrides). */
static struct { HostAdxf *f; char *buf; int64_t off; size_t want, total; } job;
static void image_read(void *arg) {
    HostAdxf *f = job.f;
    const int ok = !job.want || !psp_disc_read_at((uint64_t)job.off, job.buf, job.want);
    (void)arg;
    if (!ok) memset(job.buf, 0, job.total);
    else memset(job.buf + job.want, 0, job.total - job.want);
    job.f = 0;
    f->stat = ok ? ADXF_STAT_READEND : ADXF_STAT_ERROR;
}
static int image_async(void) {
    static int on = -1;
    const char *e;
    if (on < 0) on = (e = getenv("ASYNC_LOAD")) && *e ? *e != '0' : !getenv("PORT_BOOT_PAD") && !getenv("PORT_BOOT_PAD_FILE") && !getenv("PORT_BOOT_STATE_HASH");
    return on;
}
static void image_wait(HostAdxf *f) { while (f->stat == ADXF_STAT_READING) psp_disc_io_wait(); }
#endif

/* Synchronous: the whole request completes before returning, GetStat then reports READEND. */
int ADXF_ReadNw(HostAdxf *f, int nsct, void *buf) {
    int64_t want, got;
    if (!f || !f->used) return -1;
    want = (int64_t)nsct * ADXF_SCT;
    if (f->pos + want > f->size) want = f->size - f->pos;
    if (want < 0) want = 0;
#ifdef __PSP__
    if (!f->fp) {
        while (job.f) psp_disc_io_wait();
        job.buf = buf; job.off = f->base + f->pos; job.want = (size_t)want; job.total = (size_t)nsct * ADXF_SCT;
        f->pos = f->pos + (int64_t)job.total > f->size ? f->size : f->pos + (int64_t)job.total;
        f->stat = ADXF_STAT_READING;
        job.f = f;
        if (!image_async() || psp_disc_io_run(image_read, 0) < 0) image_read(0);
        return nsct;
    }
#endif
    got = port_fseek64(f->fp, f->base + f->pos, SEEK_SET) ? 0 : (int64_t)fread(buf, 1, (size_t)want, f->fp);
    if (got < (int64_t)nsct * ADXF_SCT) memset((char *)buf + got, 0, (size_t)((int64_t)nsct * ADXF_SCT - got));
    /* stop at EOF; a short read at EOF still reports READEND (CRI behaviour UNVERIFIED) */
    f->pos = f->pos + (int64_t)nsct * ADXF_SCT > f->size ? f->size : f->pos + (int64_t)nsct * ADXF_SCT;
    f->stat = got == want ? ADXF_STAT_READEND : ADXF_STAT_ERROR;
    return (int)((got + ADXF_SCT - 1) / ADXF_SCT);
}
int ADXF_GetStat(HostAdxf *f) { return f && f->used ? f->stat : ADXF_STAT_ERROR; }
int ADXF_GetFsizeSct(HostAdxf *f) { return f && f->used ? (int)((f->size + ADXF_SCT - 1) / ADXF_SCT) : 0; }
int ADXF_Close(HostAdxf *f) {
#ifdef __PSP__
    if (f && f->used) image_wait(f);
#endif
    if (f && f->used) { if (f->fp) fclose(f->fp); f->used = 0; }
    return 0;
}

/* ---- sceOpen / sceLseek / sceWrite / sceClose (fileio, SCE_* flags) ---- */
enum { SCE_RDONLY = 1, SCE_WRONLY = 2, SCE_RDWR = 3, SCE_APPEND = 0x100, SCE_CREAT = 0x200, SCE_TRUNC = 0x400 };

static int host_flags(int f) {
    int h = (f & 3) == SCE_RDWR ? O_RDWR : (f & 3) == SCE_WRONLY ? O_WRONLY : O_RDONLY;
    if (f & SCE_APPEND) h |= O_APPEND;
    if (f & SCE_CREAT) h |= O_CREAT;
    if (f & SCE_TRUNC) h |= O_TRUNC;
#ifdef O_BINARY
    h |= O_BINARY;  /* Windows: no CR/LF translation on disc and card files */
#endif
    return h;
}

int sceOpen(const char *name, int flags) {
    char path[512]; int fd;
    const char *resolved;
    map_path(name, path, sizeof path);
    resolved = port_plugin_dispatch_file_open(path);
    fd = open(resolved, host_flags(flags), 0644);
    return fd < 0 ? -errno : fd;
}
int sceClose(int fd) { return close(fd) < 0 ? -errno : 0; }
int sceLseek(int fd, int off, int whence) { off_t r = lseek(fd, off, whence); return r < 0 ? -errno : (int)r; }
int sceWrite(int fd, const void *buf, int n) { ssize_t r = write(fd, buf, (size_t)n); return r < 0 ? -errno : (int)r; }

/* ---- flib file helpers (asm: flps2dmasend flFileWrite / flFileAppend) ----
   Both build "cdrom0:" + strupr(name) + ";1" and return 1, or 0 if the open fails (write result ignored).
   flFileWrite opens 0x602 (WRONLY|CREAT|TRUNC). flFileAppend opens 0x100 (APPEND, no access bits; on the
   PS2 cdrom0: is read-only anyway) then sceLseek(fd, 0, SEEK_END). The host adds WRONLY so append works;
   like the original it does not create a missing file. */
static int fl_file_put(const char *name, const void *buf, int size, int append) {
    char path[0x800]; char *p; int fd;
    snprintf(path, sizeof path, "cdrom0:%s", name);
    for (p = path + 7; *p; p++) *p = (char)toupper((unsigned char)*p);
    strncat(path, ";1", sizeof path - strlen(path) - 1);
    fd = sceOpen(path, append ? SCE_APPEND | SCE_WRONLY : SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    if (fd < 0) return 0;
    if (append) sceLseek(fd, 0, SEEK_END);
    sceWrite(fd, buf, size);
    sceClose(fd);
    return 1;
}
int flFileWrite(const char *name, const void *buf, int size) { return fl_file_put(name, buf, size, 0); }
int flFileAppend(const char *name, const void *buf, int size) { return fl_file_put(name, buf, size, 1); }

/* ---- memory card: <save>/mc<port>/<path>; async calls finish at once, sceMcSync reports them ---- */
enum { MC_FUNC_NONE = 0, MC_EXEC_FINISH = 1, MC_EXEC_IDLE = -1 };
#define MC_FD_MAX 8
static int mc_cmd, mc_result, mc_pending;
static char mc_cwd[2][256] = { "/", "/" };
static int mc_fd[MC_FD_MAX];
static int mc_fd_used[MC_FD_MAX];

static int mc_done(int cmd, int result) { mc_cmd = cmd; mc_result = result; mc_pending = 1; return 0; }

static void mc_root(int port, char *out, size_t n) { snprintf(out, n, "%s/mc%d", port_save_dir(), port & 1); }

static void mkdirs(const char *path) {
    char tmp[512], *p;
    snprintf(tmp, sizeof tmp, "%s", path);
    for (p = tmp + 1; *p; p++) if (*p == '/') { *p = 0; port_mkdir(tmp); *p = '/'; }
    port_mkdir(tmp);
}

/* Resolve a card path against the per-port cwd ("." / ".." handled) into a host path. */
static void mc_path(int port, const char *name, char *out, size_t n) {
    char full[512], norm[512] = "", *tok, *save;
    if (name[0] == '/') snprintf(full, sizeof full, "%s", name);
    else snprintf(full, sizeof full, "%s/%s", mc_cwd[port & 1], name);
    for (tok = strtok_r(full, "/", &save); tok; tok = strtok_r(0, "/", &save)) {
        if (!strcmp(tok, ".")) continue;
        if (!strcmp(tok, "..")) { char *s = strrchr(norm, '/'); if (s) *s = 0; continue; }
        strncat(norm, "/", sizeof norm - strlen(norm) - 1);
        strncat(norm, tok, sizeof norm - strlen(norm) - 1);
    }
    mc_root(port, out, n);
    strncat(out, norm, n - strlen(out) - 1);
}

int sceMcInit(void) { return 0; }

/* cmd, result are sceMcFunc* / result of the last call; returns 1 = finished, -1 = nothing pending. */
int sceMcSync(int mode, int *cmd, int *result) {
    (void)mode;
    if (!mc_pending) { if (cmd) *cmd = MC_FUNC_NONE; return MC_EXEC_IDLE; }
    mc_pending = 0;
    if (cmd) *cmd = mc_cmd;
    if (result) *result = mc_result;
    return MC_EXEC_FINISH;
}

/* type 2 = PS2 card, free in 1 KB clusters (8 MB card), format 1 = formatted. Result 0 = same card. */
int sceMcGetInfo(int port, int slot, int *type, int *free_, int *format) {
    char root[512];
    (void)slot;
    mc_root(port, root, sizeof root); mkdirs(root);
    if (type) *type = 2;
    if (free_) *free_ = 8000;
    if (format) *format = 1;
    return mc_done(1, 0);
}

int sceMcFormat(int port, int slot) { (void)slot; char r[512]; mc_root(port, r, sizeof r); mkdirs(r); return mc_done(16, 0); }
int sceMcGetEntSpace(int port, int slot, const char *path) { (void)port; (void)slot; (void)path; return mc_done(0x12, 8000); }

int sceMcMkdir(int port, int slot, const char *name) {
    char p[512]; (void)slot;
    mc_path(port, name, p, sizeof p);
    if (port_mkdir(p) < 0) return mc_done(11, errno == EEXIST ? -4 : -2);
    return mc_done(11, 0);
}

int sceMcChdir(int port, int slot, const char *newdir, char *olddir) {
    char p[512], cur[256]; struct stat st; (void)slot;
    if (olddir) strcpy(olddir, mc_cwd[port & 1]);
    mc_path(port, newdir, p, sizeof p);
    if (stat(p, &st) < 0 || !S_ISDIR(st.st_mode)) return mc_done(12, -4);
    { char root[512]; mc_root(port, root, sizeof root);
      snprintf(cur, sizeof cur, "%s", p[strlen(root)] ? p + strlen(root) : "/"); }
    strcpy(mc_cwd[port & 1], cur);
    return mc_done(12, 0);
}

int sceMcDelete(int port, int slot, const char *name) {
    char p[512]; (void)slot;
    mc_path(port, name, p, sizeof p);
#ifdef _WIN32
    /* Windows remove() deletes files only */
    if (remove(p) < 0 && _rmdir(p) < 0) return mc_done(15, errno == ENOTEMPTY ? -6 : -4);
#else
    if (remove(p) < 0) return mc_done(15, errno == ENOTEMPTY ? -6 : -4);
#endif
    return mc_done(15, 0);
}

/* sceMcTblGetDir (64 bytes): sceMcStDateTime _Create, _Modify (8 each), u32 FileSizeByte,
   u16 AttrFile, u16 Reserve1, u32 Reserve2, u32 PdaAplNo, u8 EntryName[32]. */
typedef struct { unsigned char create[8], modify[8]; uint32_t size; uint16_t attr, r1; uint32_t r2, apl; char name[32]; } McTblGetDir;

static void mc_time(time_t t, unsigned char *d) {
    struct tm tm; uint16_t y; port_localtime(&t, &tm); y = (uint16_t)(tm.tm_year + 1900);
    d[0] = 0; d[1] = tm.tm_sec; d[2] = tm.tm_min; d[3] = tm.tm_hour; d[4] = tm.tm_mday; d[5] = tm.tm_mon + 1;
    memcpy(d + 6, &y, 2);
}

static int wild(const char *pat, const char *s) {
    if (!*pat) return !*s;
    if (*pat == '*') return wild(pat + 1, s) || (*s && wild(pat, s + 1));
    return *s && (*pat == '?' || *pat == *s) && wild(pat + 1, s + 1);
}

int sceMcGetDir(int port, int slot, const char *name, unsigned mode, int maxent, McTblGetDir *tbl) {
    char p[512], dir[512], *pat; DIR *d; struct dirent *e; int n = 0; (void)slot; (void)mode;
    mc_path(port, name, p, sizeof p);
    pat = strrchr(p, '/'); *pat++ = 0; snprintf(dir, sizeof dir, "%s", p);
    if (!(d = opendir(dir))) return mc_done(13, -4);
    while ((e = readdir(d)) && n < maxent) {
        char full[1024]; struct stat st;
        if (e->d_name[0] == '.' || !wild(pat, e->d_name)) continue; /* no ./.. entries */
        snprintf(full, sizeof full, "%s/%s", dir, e->d_name);
        if (stat(full, &st) < 0) continue;
        memset(&tbl[n], 0, sizeof *tbl);
        mc_time(st.st_ctime, tbl[n].create); mc_time(st.st_mtime, tbl[n].modify);
        tbl[n].size = (uint32_t)st.st_size;
        tbl[n].attr = S_ISDIR(st.st_mode) ? 0x8427 : 0x8497; /* sceMcFileAttr{Readable|Writeable|Exec|SubDir/File|Exists} */
        snprintf(tbl[n].name, sizeof tbl[n].name, "%s", e->d_name);
        n++;
    }
    closedir(d);
    return mc_done(13, n);
}

int sceMcOpen(int port, int slot, const char *name, int mode) {
    char p[512]; int fd, i; (void)slot;
    mc_path(port, name, p, sizeof p);
    if ((fd = open(p, host_flags(mode), 0644)) < 0) return mc_done(2, -4);
    for (i = 0; i < MC_FD_MAX; i++) if (!mc_fd_used[i]) { mc_fd_used[i] = 1; mc_fd[i] = fd; return mc_done(2, i); }
    close(fd);
    return mc_done(2, -7);
}

static int mc_host_fd(int fd) { return fd >= 0 && fd < MC_FD_MAX && mc_fd_used[fd] ? mc_fd[fd] : -1; }

int sceMcClose(int fd) {
    int h = mc_host_fd(fd);
    if (h < 0) return mc_done(3, -4);
    close(h); mc_fd_used[fd] = 0;
    return mc_done(3, 0);
}
int sceMcSeek(int fd, int off, int whence) {
    int h = mc_host_fd(fd); off_t r;
    if (h < 0) return mc_done(4, -4);
    r = lseek(h, off, whence);
    return mc_done(4, r < 0 ? -4 : (int)r);
}
int sceMcRead(int fd, void *buf, int size) {
    int h = mc_host_fd(fd); ssize_t r;
    if (h < 0) return mc_done(5, -4);
    r = read(h, buf, (size_t)size);
    return mc_done(5, r < 0 ? -4 : (int)r);
}
int sceMcWrite(int fd, const void *buf, int size) {
    int h = mc_host_fd(fd); ssize_t r;
    if (h < 0) return mc_done(6, -4);
    r = write(h, buf, (size_t)size);
    return mc_done(6, r < 0 ? -4 : (int)r);
}
int sceMcFlush(int fd) {
    int h = mc_host_fd(fd);
    if (h < 0) return mc_done(10, -4);
    fsync(h);
    return mc_done(10, 0);
}
