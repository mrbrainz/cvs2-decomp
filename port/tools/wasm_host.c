/* P151: native host for the translated wasm32 boot slice; replaces the Emscripten JavaScript glue that node
   runs (libc file and clock system calls, environment, heap growth, start-up and exit). The behaviour follows
   that glue (NODERAWFS: guest paths are host paths), so the same module leaves the same memory behind.

   Host environment:
     PORT_*             passed to the guest, as port/tools/wasm_env.js does (the player settings, P160, set some:
                        wasm_host_player.c)
     PORT_BOOT_MEMDUMP  write the whole linear memory here at exit
   Written to POSIX; wasm_host_os.h supplies it on Windows (P103). */
#include "wasm_host.h"
#include "wasm_host_os.h"

/* WASI errno numbers, which Emscripten's libc uses */
static uint32_t wasi_errno(int e) {
    switch (e) {
    case EACCES: return 2;
    case EAGAIN: return 6;
    case EBADF: return 8;
    case EBUSY: return 10;
    case EEXIST: return 20;
    case EFAULT: return 21;
    case EFBIG: return 22;
    case EINTR: return 27;
    case EINVAL: return 28;
    case EIO: return 29;
    case EISDIR: return 31;
    case ELOOP: return 32;
    case EMFILE: return 33;
    case ENAMETOOLONG: return 37;
    case ENFILE: return 41;
    case ENOENT: return 44;
    case ENOMEM: return 48;
    case ENOSPC: return 51;
    case ENOSYS: return 52;
    case ENOTDIR: return 54;
    case ENOTEMPTY: return 55;
    case ENOTTY: return 59;
    case EPERM: return 63;
    case EROFS: return 69;
    case ESPIPE: return 70;
    case EXDEV: return 75;
    default: return 29;
    }
}
#define SYSFAIL ((uint32_t)-(int32_t)wasi_errno(errno)) /* the __syscall_* convention */

static uint8_t *guest(uint32_t addr, uint64_t len) {
    if ((uint64_t)addr + len > nh_mem_size()) {
        char msg[96];
        snprintf(msg, sizeof msg, "guest range 0x%x+0x%llx outside memory", addr, (unsigned long long)len);
        fprintf(stderr, "[host] %s\n", msg);
        nh_fail("trap", msg, 134);
    }
    return nh_mem() + addr;
}
static const char *guest_str(uint32_t addr) {
    uint8_t *p = guest(addr, 1);
    if (!memchr(p, 0, nh_mem_size() - addr)) guest(addr, nh_mem_size());
    return (const char *)p;
}
/* wasm memory is little-endian, as are the supported hosts */
static void put16(uint32_t a, uint16_t v) { memcpy(guest(a, 2), &v, 2); }
static void put32(uint32_t a, uint32_t v) { memcpy(guest(a, 4), &v, 4); }
static void put64(uint32_t a, uint64_t v) { memcpy(guest(a, 8), &v, 8); }
static uint32_t get32(uint32_t a) { uint32_t v; memcpy(&v, guest(a, 4), 4); return v; }

/* ---- process ------------------------------------------------------------------------------------------- */

void nh_proc_exit(uint32_t code) {
    const char *dump = getenv("PORT_BOOT_MEMDUMP");
    if (dump) {
        FILE *f = fopen(dump, "wb");
        if (!f || fwrite(nh_mem(), 1, nh_mem_size(), f) != nh_mem_size() || fclose(f)) {
            perror("[host] memory dump");
            exit(134);
        }
    }
    exit((int)code);
}
void nh_exit(uint32_t code) {
    nh_call_funcs_on_exit();
    nh_proc_exit(code);
}
void nh_abort(void) {
    fputs("[host] guest called abort()\n", stderr);
    nh_fail("abort", "guest called abort()", 134);
}
void nh_stack_overflow(uint32_t sp) {
    char msg[64];
    snprintf(msg, sizeof msg, "guest stack overflow (stack pointer 0x%x)", sp);
    fprintf(stderr, "[host] %s\n", msg);
    nh_fail("stack-overflow", msg, 134);
}

/* Emscripten's geometric growth, so that the memory size matches the node run */
uint32_t nh_resize_heap(uint32_t requested) {
    const uint64_t max = 2147483648u, old = nh_mem_size();
    int cut;
    if (requested > max) return 0;
    for (cut = 1; cut <= 4; cut *= 2) {
        double grown = old * (1 + 0.2 / cut);
        uint64_t size;
        if (grown > requested + 100663296.0) grown = requested + 100663296.0;
        size = grown > requested ? (uint64_t)grown : requested;
        size = (size + 65535) & ~(uint64_t)65535;
        if (size > max) size = max;
        if (nh_mem_grow((size - old) / 65536)) return 1;
    }
    return 0;
}

/* ---- environment and time ------------------------------------------------------------------------------ */

static int guest_var(const char *v) { return !strncmp(v, "PORT_", 5); }

uint32_t nh_environ_sizes_get(uint32_t count, uint32_t bytes) {
    uint32_t n = 0, size = 0;
    char **v;
    for (v = environ; *v; v++)
        if (guest_var(*v)) n++, size += (uint32_t)strlen(*v) + 1;
    put32(count, n);
    put32(bytes, size);
    return 0;
}
uint32_t nh_environ_get(uint32_t env, uint32_t buf) {
    char **v;
    for (v = environ; *v; v++) {
        uint32_t len = (uint32_t)strlen(*v) + 1;
        if (!guest_var(*v)) continue;
        put32(env, buf);
        memcpy(guest(buf, len), *v, len);
        env += 4;
        buf += len;
    }
    return 0;
}

uint32_t nh_clock_time_get(uint32_t clock, uint64_t precision, uint32_t out) {
    struct timespec t;
    (void)precision;
    if (clock > 3) return 28;
    clock_gettime(clock == 0 ? CLOCK_REALTIME : CLOCK_MONOTONIC, &t);
    put64(out, (uint64_t)t.tv_sec * 1000000000u + (uint64_t)t.tv_nsec);
    return 0;
}
/* the guest's wait for its frame tick (tools/wasm_sleep.js under node) */
void nh_sleep_ms(double ms) {
    static int no_pace = -1;   /* P208: PORT_NO_PACE=1 skips the 60 Hz waits (a report's replay, headless) */
    struct timespec t;
    if (no_pace < 0) { const char *e = getenv("PORT_NO_PACE"); no_pace = e && *e == '1'; }
    if (!(ms > 0) || no_pace) return;
    t.tv_sec = (time_t)(ms / 1e3);
    t.tv_nsec = (long)((ms - (double)t.tv_sec * 1e3) * 1e6);
    while (nanosleep(&t, &t) && errno == EINTR) {}
}
double nh_get_now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1000000.0;
}
double nh_date_now(void) {
    struct timespec t;
    clock_gettime(CLOCK_REALTIME, &t);
    return (double)(t.tv_sec * 1000 + t.tv_nsec / 1000000);
}
static long east_of_utc(time_t t, const struct tm *tm) {   /* seconds; tm is t's local time */
#ifdef _WIN32
    struct tm c = *tm;
    return (long)(_mkgmtime(&c) - t);
#else
    (void)t;
    return tm->tm_gmtoff;
#endif
}
uint32_t nh_localtime(uint64_t time_, uint32_t out) {
    time_t t = (time_t)(int64_t)time_;
    struct tm tm;
    int fields[9], i;
    if (!localtime_r(&t, &tm)) return 1;
    fields[0] = tm.tm_sec, fields[1] = tm.tm_min, fields[2] = tm.tm_hour, fields[3] = tm.tm_mday;
    fields[4] = tm.tm_mon, fields[5] = tm.tm_year, fields[6] = tm.tm_wday, fields[7] = tm.tm_yday;
    fields[8] = tm.tm_isdst > 0;
    for (i = 0; i < 9; i++) put32(out + 4 * i, (uint32_t)fields[i]);
    put32(out + 36, (uint32_t)east_of_utc(t, &tm));
    return 0;
}
static long utc_offset_minutes(int month) { /* east of UTC, on the 1st of the month */
    time_t now = time(NULL);
    struct tm tm;
    localtime_r(&now, &tm);
    tm.tm_mon = month, tm.tm_mday = 1, tm.tm_hour = tm.tm_min = tm.tm_sec = 0, tm.tm_isdst = -1;
    now = mktime(&tm);
    localtime_r(&now, &tm);
    return east_of_utc(now, &tm) / 60;
}
static void zone_name(uint32_t out, long east) {
    long a = labs(east);
    snprintf((char *)guest(out, 17), 17, "UTC%c%02ld%02ld", east > 0 ? '+' : '-', a / 60, a % 60); /* 0 is "-" */
}
void nh_tzset(uint32_t timezone_, uint32_t daylight_, uint32_t std_name, uint32_t dst_name) {
    long winter = utc_offset_minutes(0), summer = utc_offset_minutes(6);
    long standard = winter < summer ? winter : summer;
    put32(timezone_, (uint32_t)(-standard * 60));
    put32(daylight_, winter != summer);
    zone_name(summer > winter ? std_name : dst_name, winter);
    zone_name(summer > winter ? dst_name : std_name, summer);
}

/* ---- files --------------------------------------------------------------------------------------------- */

/* directory listings of open directory descriptors (__syscall_getdents64) */
#define MAX_DIRS 16
static struct { int fd, count; struct dirent **names; uint64_t pos; } dirs[MAX_DIRS];

static void forget_dir(int fd) {
    int i, k;
    for (i = 0; i < MAX_DIRS; i++)
        if (dirs[i].names && dirs[i].fd == fd) {
            for (k = 0; k < dirs[i].count; k++) free(dirs[i].names[k]);
            free(dirs[i].names);
            dirs[i].names = NULL;
        }
}

uint32_t nh_fd_close(uint32_t fd) {
    forget_dir((int)fd);
    return close((int)fd) ? wasi_errno(errno) : 0;
}
static uint32_t vectored(uint32_t fd, uint32_t iov, uint32_t count, uint32_t done, int writing) {
    uint32_t total = 0, i;
    for (i = 0; i < count; i++) {
        uint32_t ptr = get32(iov + 8 * i), len = get32(iov + 8 * i + 4);
        ssize_t n;
        if (!len) continue;
        n = writing ? write((int)fd, guest(ptr, len), len) : read((int)fd, guest(ptr, len), len);
        if (n < 0) return wasi_errno(errno);
        total += (uint32_t)n;
        if ((uint32_t)n < len) break;
    }
    put32(done, total);
    return 0;
}
uint32_t nh_fd_read(uint32_t fd, uint32_t iov, uint32_t count, uint32_t done) { return vectored(fd, iov, count, done, 0); }
uint32_t nh_fd_write(uint32_t fd, uint32_t iov, uint32_t count, uint32_t done) { return vectored(fd, iov, count, done, 1); }
uint32_t nh_fd_seek(uint32_t fd, uint64_t offset, uint32_t whence, uint32_t out) {
    off_t at;
    if (whence > 2) return 28;
    at = lseek((int)fd, (off_t)(int64_t)offset, whence == 0 ? SEEK_SET : whence == 1 ? SEEK_CUR : SEEK_END);
    if (at < 0) return wasi_errno(errno);
    if (!offset && !whence) forget_dir((int)fd);
    put64(out, (uint64_t)at);
    return 0;
}
uint32_t nh_fd_sync(uint32_t fd) { return fsync((int)fd) ? wasi_errno(errno) : 0; }

uint32_t nh_fd_fdstat_get(uint32_t fd, uint32_t out) {
    struct stat s;
    if (fstat((int)fd, &s)) return wasi_errno(errno);
    memset(guest(out, 24), 0, 24); /* file type, no flags or rights, as the glue */
    *guest(out, 1) = isatty((int)fd) ? 2 : S_ISDIR(s.st_mode) ? 3 : S_ISLNK(s.st_mode) ? 7 : 4;
    return 0;
}

static int host_dirfd(uint32_t dirfd) { return (int32_t)dirfd == -100 ? AT_FDCWD : (int)dirfd; }

/* guest (musl, wasm32) open flags */
static const struct { uint32_t guest; int host; } open_flags[] = {
    { 0100, O_CREAT }, { 0200, O_EXCL }, { 01000, O_TRUNC }, { 02000, O_APPEND }, { 04000, O_NONBLOCK },
    { 0200000, O_DIRECTORY }, { 0400000, O_NOFOLLOW }, { 02000000, O_CLOEXEC },
};
#define NFLAGS (sizeof open_flags / sizeof *open_flags)

uint32_t nh_openat(uint32_t dirfd, uint32_t path, uint32_t flags, uint32_t varargs) {
    int host = (int)(flags & 3), mode = varargs ? (int)get32(varargs) : 0, fd;
    size_t i;
    for (i = 0; i < NFLAGS; i++)
        if (flags & open_flags[i].guest) host |= open_flags[i].host;
    fd = openat(host_dirfd(dirfd), guest_str(path), host, mode);
    return fd < 0 ? SYSFAIL : (uint32_t)fd;
}
uint32_t nh_fcntl(uint32_t fd, uint32_t cmd, uint32_t varargs) {
    int r, host;
    size_t i;
    if (fcntl((int)fd, F_GETFD) < 0) return SYSFAIL;
    switch (cmd) {
    case 0: /* F_DUPFD */
        r = fcntl((int)fd, F_DUPFD, (int)get32(varargs));
        return r < 0 ? SYSFAIL : (uint32_t)r;
    case 1: case 2: case 13: case 14: return 0;
    case 3: /* F_GETFL */
        if ((host = fcntl((int)fd, F_GETFL)) < 0) return SYSFAIL;
        r = host & O_ACCMODE;
        for (i = 0; i < NFLAGS; i++)
            if (host & open_flags[i].host) r |= (int)open_flags[i].guest;
        return (uint32_t)r;
    case 4: { /* F_SETFL */
        uint32_t g = get32(varargs);
        host = (g & 02000 ? O_APPEND : 0) | (g & 04000 ? O_NONBLOCK : 0);
        return fcntl((int)fd, F_SETFL, host) < 0 ? SYSFAIL : 0;
    }
    case 12: put16(get32(varargs), 2); return 0; /* F_GETLK: unlocked */
    default: return (uint32_t)-28;
    }
}
uint32_t nh_ioctl(uint32_t fd, uint32_t op, uint32_t varargs) {
    (void)op, (void)varargs; /* only terminal queries: musl's isatty and line buffering */
    return isatty((int)fd) ? 0 : (uint32_t)-59;
}
uint32_t nh_mkdirat(uint32_t dirfd, uint32_t path, uint32_t mode) {
    return mkdirat(host_dirfd(dirfd), guest_str(path), (mode_t)mode) ? SYSFAIL : 0;
}
uint32_t nh_unlinkat(uint32_t dirfd, uint32_t path, uint32_t flags) {
    if (flags && flags != 512) return (uint32_t)-28;
    return unlinkat(host_dirfd(dirfd), guest_str(path), flags ? AT_REMOVEDIR : 0) ? SYSFAIL : 0;
}
uint32_t nh_renameat(uint32_t olddirfd, uint32_t oldpath, uint32_t newdirfd, uint32_t newpath) { /* P191 saves */
    return renameat(host_dirfd(olddirfd), guest_str(oldpath), host_dirfd(newdirfd), guest_str(newpath)) ? SYSFAIL : 0;
}
uint32_t nh_rmdir(uint32_t path) { return rmdir(guest_str(path)) ? SYSFAIL : 0; }

static int list_filter(const struct dirent *d) { return strcmp(d->d_name, ".") && strcmp(d->d_name, ".."); }
static int list_order(const struct dirent **a, const struct dirent **b) { return strcmp((*a)->d_name, (*b)->d_name); }

uint32_t nh_getdents(uint32_t fd, uint32_t out, uint32_t count) {
    const uint32_t size = 280; /* guest struct dirent */
    uint32_t written = 0;
    int i, slot = -1;
    for (i = 0; i < MAX_DIRS; i++) {
        if (dirs[i].names && dirs[i].fd == (int)fd) break;
        if (!dirs[i].names) slot = i;
    }
    if (i == MAX_DIRS) {
        char path[4096];
        struct stat s;
        if (fstat((int)fd, &s)) return SYSFAIL;
        if (!S_ISDIR(s.st_mode)) return (uint32_t)-54;
#ifdef __APPLE__
        if (fcntl((int)fd, F_GETPATH, path)) return SYSFAIL;
#elif defined(_WIN32)
        if (nhw_fd_path((int)fd, path, sizeof path)) return SYSFAIL;
#else
        snprintf(path, sizeof path, "/proc/self/fd/%u", fd);
#endif
        if (slot < 0) return (uint32_t)-33;
        i = slot;
        dirs[i].count = scandir(path, &dirs[i].names, list_filter, list_order);
        if (dirs[i].count < 0) return SYSFAIL;
        dirs[i].fd = (int)fd;
        dirs[i].pos = 0;
    }
    /* entries 0 and 1 are "." and "..", as node's listing has them */
    while (dirs[i].pos < (uint64_t)dirs[i].count + 2 && written + size <= count) {
        uint64_t k = dirs[i].pos++;
        const char *name = k == 0 ? "." : k == 1 ? ".." : dirs[i].names[k - 2]->d_name;
        uint8_t type = k < 2 ? 4 : dirs[i].names[k - 2]->d_type; /* DT_* agree */
        uint32_t d = out + written;
        memset(guest(d, size), 0, size);
        put64(d, k < 2 ? k + 1 : dirs[i].names[k - 2]->d_ino);
        put64(d + 8, (k + 1) * size);
        put16(d + 16, (uint16_t)size);
        *guest(d + 18, 1) = type;
        snprintf((char *)guest(d + 19, 256), 256, "%s", name);
        written += size;
    }
    return written;
}

static uint32_t write_stat(uint32_t b, const struct stat *s) {
    int i;
#ifdef __APPLE__
    const struct timespec times[3] = { s->st_atimespec, s->st_mtimespec, s->st_ctimespec };
#else
    const struct timespec times[3] = { s->st_atim, s->st_mtim, s->st_ctim };
#endif
    put32(b, (uint32_t)s->st_dev);
    put32(b + 4, s->st_mode);
    put32(b + 8, (uint32_t)s->st_nlink);
    put32(b + 12, s->st_uid);
    put32(b + 16, s->st_gid);
    put32(b + 20, (uint32_t)s->st_rdev);
    put64(b + 24, (uint64_t)s->st_size);
    put32(b + 32, 4096);
    put32(b + 36, (uint32_t)s->st_blocks);
    for (i = 0; i < 3; i++) { /* millisecond resolution, as node's Date */
        put64(b + 40 + 16 * i, (uint64_t)times[i].tv_sec);
        put32(b + 48 + 16 * i, (uint32_t)(times[i].tv_nsec / 1000000 * 1000000));
    }
    put64(b + 88, s->st_ino);
    return 0;
}
uint32_t nh_stat(uint32_t path, uint32_t buf) {
    struct stat s;
    return stat(guest_str(path), &s) ? SYSFAIL : write_stat(buf, &s);
}
uint32_t nh_lstat(uint32_t path, uint32_t buf) {
    struct stat s;
    return lstat(guest_str(path), &s) ? SYSFAIL : write_stat(buf, &s);
}
uint32_t nh_fstat(uint32_t fd, uint32_t buf) {
    struct stat s;
    return fstat((int)fd, &s) ? SYSFAIL : write_stat(buf, &s);
}
uint32_t nh_fstatat(uint32_t dirfd, uint32_t path, uint32_t buf, uint32_t flags) {
    const char *p = guest_str(path);
    struct stat s;
    if (!*p && (flags & 4096)) /* AT_EMPTY_PATH */
        return (int32_t)dirfd == -100 ? nh_stat(path, buf) : nh_fstat(dirfd, buf);
    return fstatat(host_dirfd(dirfd), p, &s, flags & 256 ? AT_SYMLINK_NOFOLLOW : 0) ? SYSFAIL : write_stat(buf, &s);
}

/* ---- start-up ------------------------------------------------------------------------------------------ */

static int host_argc;
static char **host_argv;

static uint32_t push_string(const char *s) {
    uint32_t len = (uint32_t)strlen(s) + 1, at = nh_stack_alloc(len);
    memcpy(guest(at, len), s, len);
    return at;
}

static void start(void) {
    uint32_t end, argv, i;
    nh_instantiate();
    nh_stack_init();
    end = nh_stack_end(); /* the glue's stack cookies and address-0 marker: guest memory then equals node's */
    if (!end) end = 4;
    put32(end, 0x02135467);
    put32(end + 4, 0x89BACDFE);
    put32(0, 0x63736d65);
    nh_set_stack_limits(nh_stack_base(), nh_stack_end());
    nh_call_ctors();
    argv = nh_stack_alloc((uint32_t)(host_argc + 1) * 4);
    for (i = 0; i < (uint32_t)host_argc; i++)
        put32(argv + 4 * i, push_string(i ? host_argv[i] : "./this.program"));
    put32(argv + 4 * i, 0);
    nh_exit(nh_call_main((uint32_t)host_argc, argv));
}

int main(int argc, char **argv) {
#ifdef _WIN32
    nhw_init();
#endif
    nh_player_init(&argc, argv);   /* P160: --play/--disc/--save and game.ini; the rest goes to the guest */
    nh_install_crash_handlers();
    host_argc = argc;
    host_argv = argv;
    nh_run_guarded(start);
    return 0;
}
