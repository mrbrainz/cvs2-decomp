/* P103: the POSIX calls of the native host over Win32 and the UCRT (wasm_host_win.h). Windows 10 1903 or later:
   wasm_host.manifest makes UTF-8 the code page of the A functions and the C runtime. */
#ifdef _WIN32
#include "wasm_host_os.h"
#include <stdarg.h>

static void no_invalid_parameter(const wchar_t *e, const wchar_t *fn, const wchar_t *f, unsigned l, uintptr_t r) {
    (void)e, (void)fn, (void)f, (void)l, (void)r;
}
void nhw_init(void) {
    _set_invalid_parameter_handler(no_invalid_parameter);   /* a bad descriptor is EBADF, not the end of the process */
    _setmode(1, _O_BINARY);
    _setmode(2, _O_BINARY);
    setvbuf(stderr, NULL, _IONBF, 0);
}

/* ---- crashes ---- */

static void (*crash_report)(const char *);
static LONG WINAPI unhandled(EXCEPTION_POINTERS *x) {
    char msg[96];
    snprintf(msg, sizeof msg, "host exception 0x%08lx at %p", (unsigned long)x->ExceptionRecord->ExceptionCode,
             x->ExceptionRecord->ExceptionAddress);
    if (crash_report) crash_report(msg);
    TerminateProcess(GetCurrentProcess(), 134);
    return EXCEPTION_EXECUTE_HANDLER;
}
void nhw_install_crash_handler(void (*report)(const char *)) {
    crash_report = report;
    SetUnhandledExceptionFilter(unhandled);
}
const char *nhw_strsignal(int sig) {
    return sig == SIGABRT ? "Aborted" : sig == SIGILL ? "Illegal instruction" : sig == SIGFPE ? "Arithmetic exception" : "signal";
}

/* ---- files ---- */

#define MAX_DIR_FDS 16
static struct { int used, fd; char path[1024]; } dir_fds[MAX_DIR_FDS];

static const char *dir_of(int fd) {
    int i;
    for (i = 0; i < MAX_DIR_FDS; i++)
        if (dir_fds[i].used && dir_fds[i].fd == fd) return dir_fds[i].path;
    return NULL;
}
static int relative_to_fd(int dirfd, const char *path) {   /* the module's libc passes AT_FDCWD or a full path */
    if (dirfd == AT_FDCWD || path[0] == '/' || path[0] == '\\' || (path[0] && path[1] == ':')) return 0;
    errno = EBADF;
    return 1;
}
static struct timespec seconds(__time64_t t) {
    struct timespec s;
    s.tv_sec = (time_t)t;
    s.tv_nsec = 0;
    return s;
}
static int convert(const struct _stat64 *in, struct nhw_stat *s) {
    memset(s, 0, sizeof *s);
    s->st_dev = in->st_dev;
    s->st_mode = in->st_mode;
    s->st_nlink = (uint32_t)in->st_nlink;
    s->st_rdev = in->st_rdev;
    s->st_size = in->st_size;
    s->st_blocks = (in->st_size + 511) / 512;
    s->st_atim = seconds(in->st_atime);
    s->st_mtim = seconds(in->st_mtime);
    s->st_ctim = seconds(in->st_ctime);
    return 0;
}
int nhw_stat(const char *path, struct nhw_stat *s) {
    struct _stat64 st;
    char p[1024];
    size_t n = strlen(path);
    if (n >= sizeof p) { errno = ENAMETOOLONG; return -1; }
    memcpy(p, path, n + 1);
    while (n > 1 && (p[n - 1] == '/' || p[n - 1] == '\\') && p[n - 2] != ':') p[--n] = 0;   /* _stat64 refuses "dir/" */
    return _stat64(p, &st) ? -1 : convert(&st, s);
}
int nhw_fstat(int fd, struct nhw_stat *s) {
    struct _stat64 st;
    const char *dir = dir_of(fd);
    if (dir) return nhw_stat(dir, s);
    return _fstat64(fd, &st) ? -1 : convert(&st, s);
}
int nhw_fstatat(int dirfd, const char *path, struct nhw_stat *s, int flags) {
    (void)flags;
    return relative_to_fd(dirfd, path) ? -1 : nhw_stat(path, s);
}
int nhw_openat(int dirfd, const char *path, int flags, int mode) {
    struct nhw_stat s;
    int fd, i, found, is_dir;
    (void)mode;   /* 0444 would make the file read-only for good */
    if (relative_to_fd(dirfd, path)) return -1;
    found = !nhw_stat(path, &s);
    is_dir = found && S_ISDIR(s.st_mode);
    if (!is_dir) {
        if (flags & O_DIRECTORY) { errno = found ? ENOTDIR : ENOENT; return -1; }
        return _open(path, flags | _O_BINARY, _S_IREAD | _S_IWRITE);
    }
    if (flags & O_ACCMODE) { errno = EISDIR; return -1; }
    for (i = 0; i < MAX_DIR_FDS && dir_fds[i].used; i++) {}
    if (i == MAX_DIR_FDS) { errno = EMFILE; return -1; }
    if ((fd = _open("NUL", _O_RDONLY | _O_BINARY)) < 0) return -1;
    dir_fds[i].used = 1;
    dir_fds[i].fd = fd;
    snprintf(dir_fds[i].path, sizeof dir_fds[i].path, "%s", path);
    return fd;
}
int nhw_close(int fd) {
    int i;
    for (i = 0; i < MAX_DIR_FDS; i++)
        if (dir_fds[i].used && dir_fds[i].fd == fd) dir_fds[i].used = 0;
    return _close(fd);
}
int nhw_fsync(int fd) { return dir_of(fd) ? 0 : _commit(fd); }
int nhw_fcntl(int fd, int cmd, ...) {
    if (_get_osfhandle(fd) == -1) { errno = EBADF; return -1; }
    return cmd == F_DUPFD ? _dup(fd) : cmd == F_GETFL ? (dir_of(fd) ? _O_RDONLY : _O_RDWR) : 0;
}
int nhw_mkdirat(int dirfd, const char *path, int mode) {
    (void)mode;
    return relative_to_fd(dirfd, path) ? -1 : _mkdir(path);
}
int nhw_unlinkat(int dirfd, const char *path, int flags) {
    if (relative_to_fd(dirfd, path)) return -1;
    return flags & AT_REMOVEDIR ? _rmdir(path) : _unlink(path);
}
int nhw_renameat(int olddir, const char *from, int newdir, const char *to) {   /* replaces `to`, as POSIX does */
    DWORD e;
    if (relative_to_fd(olddir, from) || relative_to_fd(newdir, to)) return -1;
    if (MoveFileExA(from, to, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return 0;
    e = GetLastError();
    errno = e == ERROR_FILE_NOT_FOUND || e == ERROR_PATH_NOT_FOUND ? ENOENT : EACCES;
    return -1;
}
int nhw_fd_path(int fd, char *out, size_t n) {
    const char *dir = dir_of(fd);
    DWORD len;
    if (dir) { snprintf(out, n, "%s", dir); return 0; }
    len = GetFinalPathNameByHandleA((HANDLE)_get_osfhandle(fd), out, (DWORD)n, 0);
    if (len && len < n) return 0;
    errno = EBADF;
    return -1;
}

/* ---- directory listings ---- */

struct nhw_dir { HANDLE find; WIN32_FIND_DATAA data; int first; struct nhw_dirent entry; };

nhw_DIR *nhw_opendir(const char *path) {
    char pattern[1100];
    nhw_DIR *d = calloc(1, sizeof *d);
    if (!d) return NULL;
    snprintf(pattern, sizeof pattern, "%s/*", path);
    d->find = FindFirstFileA(pattern, &d->data);
    if (d->find == INVALID_HANDLE_VALUE) { free(d); errno = ENOENT; return NULL; }
    d->first = 1;
    return d;
}
struct nhw_dirent *nhw_readdir(nhw_DIR *d) {
    if (!d->first && !FindNextFileA(d->find, &d->data)) return NULL;
    d->first = 0;
    d->entry.d_type = d->data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ? DT_DIR : DT_REG;
    snprintf(d->entry.d_name, sizeof d->entry.d_name, "%s", d->data.cFileName);
    d->entry.d_ino = 1;
    return &d->entry;
}
int nhw_closedir(nhw_DIR *d) { FindClose(d->find); free(d); return 0; }

static int (*scan_order)(const struct nhw_dirent **, const struct nhw_dirent **);   /* the main thread only */
static int by_order(const void *a, const void *b) { return scan_order((const struct nhw_dirent **)a, (const struct nhw_dirent **)b); }
int nhw_scandir(const char *path, struct nhw_dirent ***out, int (*keep)(const struct nhw_dirent *),
                int (*order)(const struct nhw_dirent **, const struct nhw_dirent **)) {
    nhw_DIR *d = nhw_opendir(path);
    struct nhw_dirent *e, **list = malloc(sizeof *list), **more;
    int n = 0;
    if (!d || !list) { if (d) nhw_closedir(d); free(list); return -1; }
    while ((e = nhw_readdir(d))) {
        if (!keep(e)) continue;
        if (!(more = realloc(list, (size_t)(n + 1) * sizeof *list))) break;
        list = more;
        if (!(list[n] = malloc(sizeof *e))) break;
        *list[n++] = *e;
    }
    nhw_closedir(d);
    scan_order = order;
    qsort(list, (size_t)n, sizeof *list, by_order);
    *out = list;
    return n;
}

/* ---- environment, time, threads ---- */

int nhw_setenv(const char *name, const char *value, int overwrite) {
    return !overwrite && getenv(name) ? 0 : _putenv_s(name, value);
}
int nhw_clock_gettime(int clock, struct timespec *t) {
    if (clock == CLOCK_REALTIME) {
        FILETIME f;
        uint64_t v;
        GetSystemTimePreciseAsFileTime(&f);
        v = ((uint64_t)f.dwHighDateTime << 32 | f.dwLowDateTime) - 116444736000000000u;   /* 100 ns since 1601 -> 1970 */
        t->tv_sec = (time_t)(v / 10000000);
        t->tv_nsec = (long)(v % 10000000 * 100);
    } else {
        LARGE_INTEGER f, c;
        QueryPerformanceFrequency(&f);
        QueryPerformanceCounter(&c);
        t->tv_sec = (time_t)(c.QuadPart / f.QuadPart);
        t->tv_nsec = (long)(c.QuadPart % f.QuadPart * 1000000000 / f.QuadPart);
    }
    return 0;
}
/* Sleep() wakes on the 15.6 ms system tick, about one frame: the frame wait needs the high-resolution timer
   (Windows 10 1803). */
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 2
#endif
int nhw_nanosleep(const struct timespec *t, struct timespec *left) {
    static _Thread_local HANDLE timer;
    LARGE_INTEGER due;
    (void)left;
    due.QuadPart = -(int64_t)(t->tv_sec * 10000000 + t->tv_nsec / 100);
    if (!due.QuadPart) return 0;
    if (!timer) timer = CreateWaitableTimerExA(NULL, NULL, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    if (timer && SetWaitableTimer(timer, &due, 0, NULL, NULL, FALSE)) WaitForSingleObject(timer, INFINITE);
    else Sleep((DWORD)(-due.QuadPart / 10000));
    return 0;
}

struct start { void *(*body)(void *); void *arg; };
static unsigned __stdcall thread_main(void *p) {
    struct start s = *(struct start *)p;
    free(p);
    s.body(s.arg);
    return 0;
}
int nhw_thread_create(HANDLE *t, void *(*body)(void *), void *arg) {
    struct start *s = malloc(sizeof *s);
    if (!s) return ENOMEM;
    s->body = body;
    s->arg = arg;
    if ((*t = (HANDLE)_beginthreadex(NULL, 0, thread_main, s, 0, NULL))) return 0;
    free(s);
    return EAGAIN;
}
int nhw_cond_timedwait(CONDITION_VARIABLE *c, SRWLOCK *m, const struct timespec *until) {
    struct timespec now;
    int64_t ms;
    nhw_clock_gettime(CLOCK_REALTIME, &now);
    ms = (int64_t)(until->tv_sec - now.tv_sec) * 1000 + (until->tv_nsec - now.tv_nsec) / 1000000;
    return SleepConditionVariableSRW(c, m, ms > 0 ? (DWORD)ms : 0, 0) ? 0 : ETIMEDOUT;
}
#else
typedef int nhw_not_windows;
#endif
