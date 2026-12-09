/* supplement/supplement_crt0 ee-gcc2.9-991111 -O2 -G0 */
/* SCE crt0 supplement (not newlib): written from the asm in the 2026-12-09 library swarm. */
struct SemaParam {
    int count;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};
extern int __sce_sema_id;
extern int __sce_eh_sema_id;
int CreateSema(struct SemaParam *);
void supplement_crt0(void) {
    struct SemaParam sp;
    struct SemaParam eh;
    sp.maxCount = 1;
    sp.initCount = 1;
    eh.maxCount = 1;
    eh.initCount = 1;
    __sce_sema_id = CreateSema(&sp);
    __sce_eh_sema_id = CreateSema(&eh);
}
