/* P103: POSIX names for the native host on Windows (wasm_host_os.h, wasm_host_win.c). Only what the host uses.
   Paths are UTF-8 (wasm_host.manifest sets the process code page) with '/' or '\\'. */
#ifndef WASM_HOST_WIN_H
#define WASM_HOST_WIN_H
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <direct.h>
#include <io.h>
#include <process.h>
#include <stddef.h>

void nhw_init(void);                                          /* first thing in main */
void nhw_install_crash_handler(void (*report)(const char *)); /* an exception nothing handled */

/* ---- files; a directory descriptor is a placeholder whose path is remembered ---- */
struct nhw_stat {
    uint32_t st_dev, st_mode, st_nlink, st_uid, st_gid, st_rdev;
    int64_t st_size, st_blocks;
    uint64_t st_ino;
    struct timespec st_atim, st_mtim, st_ctim;
};
int nhw_stat(const char *path, struct nhw_stat *s);
int nhw_fstat(int fd, struct nhw_stat *s);
int nhw_fstatat(int dirfd, const char *path, struct nhw_stat *s, int flags);
int nhw_openat(int dirfd, const char *path, int flags, int mode);
int nhw_close(int fd);
int nhw_fsync(int fd);
int nhw_fcntl(int fd, int cmd, ...);
int nhw_mkdirat(int dirfd, const char *path, int mode);
int nhw_unlinkat(int dirfd, const char *path, int flags);
int nhw_renameat(int olddir, const char *from, int newdir, const char *to);
int nhw_fd_path(int fd, char *out, size_t n);                 /* 0 on success */
#undef stat
#undef fstat
#undef lstat
#undef off_t
#undef environ
#define stat nhw_stat
#define lstat nhw_stat
#define fstat nhw_fstat
#define fstatat nhw_fstatat
#define openat nhw_openat
#define close nhw_close
#define fsync nhw_fsync
#define fcntl nhw_fcntl
#define mkdirat nhw_mkdirat
#define mkdir(path, mode) nhw_mkdirat(AT_FDCWD, path, mode)
#define unlinkat nhw_unlinkat
#define renameat nhw_renameat
#define rename(from, to) nhw_renameat(AT_FDCWD, from, AT_FDCWD, to)
#define rmdir _rmdir
#define read(fd, p, n) _read(fd, p, (unsigned)(n))
#define write(fd, p, n) _write(fd, p, (unsigned)(n))
#define lseek _lseeki64
#define isatty _isatty
#define getcwd(p, n) _getcwd(p, (int)(n))
#define fseeko _fseeki64
#define strdup _strdup
#define off_t int64_t
#define environ _environ
#ifdef _MSC_VER
typedef ptrdiff_t ssize_t;
typedef int mode_t;
#endif
#ifndef STDERR_FILENO
#define STDERR_FILENO 2
#endif
#ifndef S_ISDIR
#define S_ISDIR(m) (((m) & _S_IFMT) == _S_IFDIR)
#endif
#ifndef S_ISREG
#define S_ISREG(m) (((m) & _S_IFMT) == _S_IFREG)
#endif
#undef S_ISLNK
#define S_ISLNK(m) 0
#define AT_FDCWD (-100)
#define AT_REMOVEDIR 1
#define AT_SYMLINK_NOFOLLOW 2
#undef O_ACCMODE
#define O_ACCMODE 3
#define O_DIRECTORY 0x10000000
#define O_NOFOLLOW 0
#define O_NONBLOCK 0
#define O_CLOEXEC _O_NOINHERIT
#define F_DUPFD 0
#define F_GETFD 1
#define F_GETFL 3
#define F_SETFL 4

/* ---- directory listings ---- */
#define DT_DIR 4
#define DT_REG 8
#define dirent nhw_dirent
struct nhw_dirent { uint64_t d_ino; uint8_t d_type; char d_name[780]; };
typedef struct nhw_dir nhw_DIR;
#define DIR nhw_DIR
nhw_DIR *nhw_opendir(const char *path);
struct nhw_dirent *nhw_readdir(nhw_DIR *d);
int nhw_closedir(nhw_DIR *d);
int nhw_scandir(const char *path, struct nhw_dirent ***out, int (*keep)(const struct nhw_dirent *),
                int (*order)(const struct nhw_dirent **, const struct nhw_dirent **));
#define opendir nhw_opendir
#define readdir nhw_readdir
#define closedir nhw_closedir
#define scandir nhw_scandir

/* ---- environment, time, process ---- */
int nhw_setenv(const char *name, const char *value, int overwrite);
int nhw_clock_gettime(int clock, struct timespec *t);
int nhw_nanosleep(const struct timespec *t, struct timespec *left);
const char *nhw_strsignal(int sig);
#undef CLOCK_REALTIME
#undef CLOCK_MONOTONIC
#define CLOCK_REALTIME 0
#define CLOCK_MONOTONIC 1
#define setenv nhw_setenv
#define clock_gettime nhw_clock_gettime
#define nanosleep nhw_nanosleep
#define sleep(s) Sleep((DWORD)(s) * 1000)
#define strsignal nhw_strsignal
#undef localtime_r
#define localtime_r(t, tm) (localtime_s(tm, t) ? NULL : (tm))
#define _SC_NPROCESSORS_ONLN 0
#define sysconf(what) ((long)GetActiveProcessorCount(ALL_PROCESSOR_GROUPS))

/* ---- threads ---- */
#define pthread_t HANDLE
#define pthread_mutex_t SRWLOCK
#define pthread_cond_t CONDITION_VARIABLE
#undef PTHREAD_MUTEX_INITIALIZER
#undef PTHREAD_COND_INITIALIZER
#define PTHREAD_MUTEX_INITIALIZER SRWLOCK_INIT
#define PTHREAD_COND_INITIALIZER CONDITION_VARIABLE_INIT
int nhw_thread_create(HANDLE *t, void *(*body)(void *), void *arg);
int nhw_cond_timedwait(CONDITION_VARIABLE *c, SRWLOCK *m, const struct timespec *until);
#define pthread_create(t, attr, body, arg) nhw_thread_create(t, body, arg)
#define pthread_join(t, result) (WaitForSingleObject(t, INFINITE), CloseHandle(t))
#define pthread_detach(t) CloseHandle(t)
#define pthread_mutex_lock(m) AcquireSRWLockExclusive(m)
#define pthread_mutex_unlock(m) ReleaseSRWLockExclusive(m)
#define pthread_cond_wait(c, m) SleepConditionVariableSRW(c, m, INFINITE, 0)
#define pthread_cond_timedwait nhw_cond_timedwait
#define pthread_cond_signal(c) WakeConditionVariable(c)
#define pthread_cond_broadcast(c) WakeAllConditionVariable(c)

#endif
