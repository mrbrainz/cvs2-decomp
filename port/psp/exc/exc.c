/* cvs2exc.prx: the kernel half of the crash report (host/psp_crash.c is the
 * other). On a CPU exception it keeps the registers, parks the thread and tells
 * the game's report thread, which writes cvs2_crash.txt; without it the PSP
 * hangs, then switches off. It also reads where each thread is. The EBOOT
 * carries this module and writes it next to itself. */
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspintrman_kernel.h>
#include <pspthreadman_kernel.h>
#include <stdarg.h>
#include <stddef.h>
#include "exc_shared.h"

/* The kernel libc has no vsnprintf, which the debug screen needs: enough of
 * one for the register dump (%s %c %d %u %x %X %p, width, zero pad). */
int vsnprintf(char *buf, size_t n, const char *fmt, va_list ap)
{
    size_t o = 0;
#define PUT(ch) do { if (o + 1 < n) buf[o] = (ch); o++; } while (0)
    for (; *fmt; fmt++) {
        if (*fmt != '%') { PUT(*fmt); continue; }
        fmt++;
        int zero = 0, width = 0;
        if (*fmt == '0') { zero = 1; fmt++; }
        while (*fmt >= '0' && *fmt <= '9') width = width * 10 + (*fmt++ - '0');
        while (*fmt == 'l' || *fmt == 'h') fmt++;
        char tmp[16];
        int len = 0, neg = 0;
        unsigned v;
        const char *str = NULL;
        switch (*fmt) {
        case 's': str = va_arg(ap, const char *); if (!str) str = "(null)"; break;
        case 'c': tmp[len++] = (char)va_arg(ap, int); break;
        case 'd': {
            int d = va_arg(ap, int);
            if (d < 0) { neg = 1; v = 0u - (unsigned)d; } else v = (unsigned)d;
            do { tmp[len++] = (char)('0' + v % 10); v /= 10; } while (v);
            break;
        }
        case 'u':
            v = va_arg(ap, unsigned);
            do { tmp[len++] = (char)('0' + v % 10); v /= 10; } while (v);
            break;
        case 'p': case 'x': case 'X': {
            const char *dig = *fmt == 'x' ? "0123456789abcdef" : "0123456789ABCDEF";
            v = *fmt == 'p' ? (unsigned)(size_t)va_arg(ap, void *) : va_arg(ap, unsigned);
            do { tmp[len++] = dig[v & 15]; v >>= 4; } while (v);
            break;
        }
        case '%': PUT('%'); continue;
        default: PUT('%'); PUT(*fmt); continue;
        }
        if (str) { while (*str) PUT(*str++); continue; }
        if (neg) PUT('-');
        for (int k = len + neg; k < width; k++) PUT(zero ? '0' : ' ');
        while (len) PUT(tmp[--len]);
    }
    if (n) buf[o < n ? o : n - 1] = 0;
#undef PUT
    return (int)o;
}

PSP_MODULE_INFO("cvs2exc", 0x1000, 2, 0);
PSP_NO_CREATE_MAIN_THREAD();

unsigned trap_regs[EXC_NREG + 1];   /* the last word counts exceptions: the first one is kept */
static ExcShared *S;

int sceKernelRegisterDefaultExceptionHandler(void *func);
void cvs2exc_trap(void);

/* Not pspDebugInstallErrorHandler: it returns to its handler with the status
 * register as it was, and a user thread cannot run kernel code. This does what
 * PSPLink's handler does: go on in kernel mode as if the thread had made a
 * system call, on its kernel stack and with a system call context linked into
 * its control block. A stack of our own hangs the PSP at the first wait.
 * The first two words are the exception manager's. cop0 control: 0 EPC,
 * 2 status, 3 cause, 4 v0, 5 v1, 15 kernel stack, 16 thread control block. */
__asm__(
    ".set push\n.set noreorder\n.set noat\n"
    ".globl cvs2exc_trap\n.ent cvs2exc_trap\n"
    "cvs2exc_trap:\n"
    "nop\nnop\n"
    "lui $2, %hi(trap_regs)\naddiu $2, $2, %lo(trap_regs)\n"
    "lw $3, 39*4($2)\n"
    "bnez $3, 1f\nnop\n"
    "sw $0, 0($2)\nsw $1, 4($2)\n"
    "cfc0 $1, $4\nsw $1, 8($2)\ncfc0 $1, $5\nsw $1, 12($2)\n"
    "sw $4, 16($2)\nsw $5, 20($2)\nsw $6, 24($2)\nsw $7, 28($2)\n"
    "sw $8, 32($2)\nsw $9, 36($2)\nsw $10, 40($2)\nsw $11, 44($2)\n"
    "sw $12, 48($2)\nsw $13, 52($2)\nsw $14, 56($2)\nsw $15, 60($2)\n"
    "sw $16, 64($2)\nsw $17, 68($2)\nsw $18, 72($2)\nsw $19, 76($2)\n"
    "sw $20, 80($2)\nsw $21, 84($2)\nsw $22, 88($2)\nsw $23, 92($2)\n"
    "sw $24, 96($2)\nsw $25, 100($2)\nsw $26, 104($2)\nsw $27, 108($2)\n"
    "sw $28, 112($2)\nsw $29, 116($2)\nsw $30, 120($2)\nsw $31, 124($2)\n"
    "mflo $5\nsw $5, 33*4($2)\nmfhi $5\nsw $5, 34*4($2)\n"
    "mfc0 $5, $8\nnop\nsw $5, 35*4($2)\n"
    "cfc0 $5, $3\nsw $5, 36*4($2)\n"
    "cfc0 $5, $0\nsw $5, 37*4($2)\n"
    "cfc0 $4, $2\nsw $4, 32*4($2)\n"
    "lui $5, 0x2000\nand $5, $5, $4\n"
    "beqz $5, 1f\nsw $0, 38*4($2)\n"
    "cfc1 $5, $31\nnop\nsw $5, 38*4($2)\nctc1 $0, $31\n"
    "1:\n"
    "addiu $4, $3, 1\nsw $4, 39*4($2)\n"
    "move $4, $3\n"                                     /* trap_park(which) */
    "cfc0 $8, $2\ncfc0 $11, $15\nandi $10, $8, 0x18\n"
    "movz $11, $29, $10\n"                              /* kernel code: the stack it is on */
    "addiu $11, $11, -32\n"
    "sw $8, 0($11)\ncfc0 $9, $0\nsw $9, 4($11)\nsw $29, 8($11)\nsw $31, 12($11)\n"
    "sw $27, 16($11)\nsw $0, 20($11)\nsw $0, 24($11)\nsw $0, 28($11)\n"
    "cfc0 $9, $16\nbeqz $9, 2f\nmove $29, $11\n"
    "lw $10, 0($9)\nsw $10, 28($29)\nsw $29, 0($9)\n"
    "2:\n"
    "li $9, -28\nand $8, $8, $9\nnop\nnop\nmtc0 $8, $12\nnop\nnop\n"   /* kernel mode, interrupts still off */
    "move $27, $0\n"
    "lui $2, %hi(trap_park)\naddiu $2, $2, %lo(trap_park)\n"
    "jr $2\naddiu $29, $29, -32\n"
    ".end cvs2exc_trap\n.set pop\n");

/* The crash hit where no thread may wait (interrupt code): no file then. */
static void on_screen(void)
{
    const unsigned *r = trap_regs;
    pspDebugScreenInit();
    pspDebugScreenSetBackColor(0x00400000);
    pspDebugScreenClear();
    pspDebugScreenPrintf("CvS2 crashed and cannot write a report. Photograph this screen.\n\n");
    pspDebugScreenPrintf("EPC %08X  RA %08X  BadVAddr %08X\nCause %08X  Status %08X\nSP %08X\n\n",
                         r[EXC_EPC], r[31], r[EXC_BADVADDR], r[EXC_CAUSE], r[EXC_STATUS], r[29]);
    for (int i = 1; i < 29; i++)
        pspDebugScreenPrintf("r%02d %08X%s", i, r[i], i % 4 ? "  " : "\n");
}

/* A bar at the top of both frame buffers, no calls: how far a crash got if the
 * PSP then hangs. Red: caught. Yellow: interrupts on. */
static void bar(int row, unsigned color)
{
    for (int b = 0; b < 2; b++)
        for (int y = row * 10; y < row * 10 + 10; y++)
            for (int x = 0; x < 480; x++)
                ((volatile unsigned *)0xA4000000)[(b * 272 + y) * 512 + x] = color;
}

__attribute__((used, noreturn)) void trap_park(int which)
{
    int intr = sceKernelIsIntrContext();
    if (which == 0) bar(0, 0xFF0000FF);
    if (which == 0 && S) {
        for (int i = 0; i < EXC_NREG; i++) S->regs[i] = trap_regs[i];
        S->crash_thread = intr ? -1 : sceKernelGetThreadId();
    }
    if (intr) {
        if (which == 0) on_screen();
        for (;;) ;
    }
    __asm__ volatile("mfc0 $8, $12\n ori $8, $8, 1\n mtc0 $8, $12\n nop\n nop\n"
                     "li $8, 1\n mtic $8, $0\n nop\n nop\n" ::: "$8");
    if (which == 0) bar(1, 0xFF00FFFF);
    if (which == 0 && S) S->crashed = 1;
    if (sceKernelDelayThread(100000) < 0) {
        if (which == 0) on_screen();
        for (;;) ;
    }
    for (;;) sceKernelDelayThread(1000000);
}

static int kptr(const void *p)
{
    unsigned a = (unsigned)p;
    return !(a & 3) && a >= 0x88000000u && a < 0x88800000u;
}

static int info_thread(SceSize args, void *argp)
{
    static const unsigned char ge[8] = { 0x40, 0x41, 0x42, 0x43, 0x44, 0x48, 0xC1, 0xC2 };
    (void)args;
    (void)argp;
    for (;;) {
        sceKernelDelayThread(100000);
        if (!S->want) continue;
        for (int i = 0; i < S->nthreads && i < EXC_THREADS; i++) {
            SceKernelThreadKInfo k;
            ExcThread *t = &S->threads[i];
            for (unsigned j = 0; j < sizeof k; j++) ((char *)&k)[j] = 0;
            k.size = sizeof k;
            if (sceKernelReferThreadDebugStatus(t->id, &k) < 0) continue;
            if (kptr(k.thContext)) {   /* 6.60 lays it out otherwise than the SDK: go by value */
                const unsigned *w = (const unsigned *)k.thContext, lo = (unsigned)k.stack, hi = lo + (unsigned)k.stackSize;
                unsigned low = 0;
                int k0 = -1;
                for (int j = 0, n = 0; j < 96; j++) {
                    if (n < 8 && !(w[j] & 3) && w[j] >= S->text_lo && w[j] < S->text_hi) t->code[n++] = w[j];
                    if ((w[j] & 3) || w[j] < lo || w[j] >= hi) continue;
                    if (k0 < 0 && w[j] == hi - 0x100) k0 = j;   /* $26 of every thread: the top 256 bytes of its stack */
                    else if (!low || w[j] < low) low = w[j];
                }
                /* $29 is three on; without a $26, the lowest address is the best guess */
                if (k0 < 0) t->sp = low;
                else if (w[k0 + 3] >= lo && w[k0 + 3] < hi) t->sp = w[k0 + 3];
            }
            if (kptr(k.scContext)) {
                t->user_pc = k.scContext->epc;
                t->user_sp = k.scContext->sp;
                t->user_ra = k.scContext->ra;
            }
        }
        for (int i = 0; i < 8; i++) S->ge[i] = ((volatile unsigned *)0xBD400000)[ge[i]];
        __asm__ volatile("sync");
        S->want = 0;
    }
    return 0;
}

int module_start(SceSize args, void *argp)
{
    SceUID t;
    if (args < 4 || !argp) return 1;
    S = *(ExcShared **)argp;
    if (((unsigned)S & 3) || (unsigned)S < 0x08800000u || (unsigned)S >= 0x0C000000u || S->magic != EXC_MAGIC) return 1;
    if (sceKernelRegisterDefaultExceptionHandler((void *)cvs2exc_trap) >= 0) S->ready = 1;
    t = sceKernelCreateThread("cvs2exc", info_thread, 0x10, 0x1000, 0, NULL);
    if (t >= 0) sceKernelStartThread(t, 0, NULL);
    return 0;
}

int module_stop(SceSize args, void *argp)
{
    (void)args;
    (void)argp;
    return 1;   /* stays until the game ends */
}
