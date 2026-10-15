/* flib memory-card glue state (flupdate: ps2McInit/ps2McSync, wrappers ps2Mc* in pshl15).
   Offsets are the PS2 layout (Ps2_card_work size 0x64); pointer fields widen on a 64-bit host. */
#ifndef PORT_MC_H
#define PORT_MC_H

typedef struct {
    int retry;          /* 0x00 tries left; a wrapper sets 5 when it is 0, ps2McSync decrements on error */
    int cmd;            /* 0x04 sceMcFunc* of the pending call (0 = none); sceMcSync writes it back */
    int result;         /* 0x08 sceMcSync result */
    int port, slot;     /* 0x0C, 0x10 */
    const char *name;   /* 0x14 GetInfo/Chdir/Mkdir/GetDir/Open/Delete/GetEntSpace path */
    int maxent;         /* 0x18 GetDir */
    void *table;        /* 0x1C GetDir */
    int mode;           /* 0x20 Open */
    int fd;             /* 0x24 Close/Seek/Read/Write/Flush */
    int offset, whence; /* 0x28, 0x2C Seek */
    void *buf;          /* 0x30 Read/Write */
    int size;           /* 0x34 Read/Write */
    int pad[11];        /* to 0x64 */
} PS2_CARD_WORK;

extern PS2_CARD_WORK Ps2_card_work;
extern unsigned char Ps2_slot_work[2][12]; /* per-port GetInfo out-params (type/free/format at +0/+4/+8) */

int ps2McModuleInit(void);
int ps2McInit(void);
int ps2McSync(int wait);

#endif
