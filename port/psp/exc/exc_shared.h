/* Between the game (host/psp_crash.c, user mode) and cvs2exc.prx (kernel mode).
 * The struct is the game's; module_start gets its address. */
#ifndef CVS2_EXC_SHARED_H
#define CVS2_EXC_SHARED_H

#define EXC_MAGIC 0x43584533u
#define EXC_THREADS 24

enum { EXC_STATUS = 32, EXC_LO, EXC_HI, EXC_BADVADDR, EXC_CAUSE, EXC_EPC, EXC_FSR, EXC_NREG };

typedef struct ExcThread {
    int id;                    /* in: asked for by the game */
    unsigned code[8];          /* words of its saved registers that point into the game's code: pc, ra.. */
    unsigned sp;               /* 0: its registers are the kernel's, in a system call */
    unsigned user_pc, user_ra, user_sp;   /* its last system call */
} ExcThread;

typedef struct ExcShared {
    unsigned magic;
    volatile int ready;        /* handler installed */
    volatile int crashed;      /* regs and crash_thread are filled in */
    int crash_thread;
    unsigned regs[EXC_NREG];   /* r0-r31, then the enum */
    unsigned text_lo, text_hi;
    volatile int want;         /* game: 1 = fill threads and ge; module: back to 0 */
    int nthreads;
    ExcThread threads[EXC_THREADS];
    unsigned ge[8];            /* 0xBD400100..10C, 110, 120, 304, 308 */
} ExcShared;
#endif
