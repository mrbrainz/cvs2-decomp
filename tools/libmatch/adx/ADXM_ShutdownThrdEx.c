/* adxm/ADXM_ShutdownThrdEx — ee-gcc2.9-991111 -O2 */
typedef int s32;

s32 adxm_init_level;
volatile s32 adxm_id_main;
s32 adxm_main_prio_def;
s32 adxm_init_ex;

void adxm_ShutdownUsrIdleThrd(void);
void adxm_ShutdownMwIdleThrd(void);
void adxm_ShutdownVsyncThrd(void);
void adxm_ShutdownUsrVsyncThrd(void);
void adxm_ShutdownSafeThrd(void);
s32 GetThreadId(void);
s32 ChangeThreadPriority(s32 id, s32 prio);
void SVM_SetCbLock(void *func, void *obj);
void SVM_SetCbUnlock(void *func, void *obj);
void SVM_Finish(void);

void ADXM_ShutdownThrdEx(void) {
    adxm_init_level--;
    if (adxm_init_level == 0) {
        adxm_ShutdownUsrIdleThrd();
        adxm_ShutdownMwIdleThrd();
        adxm_ShutdownVsyncThrd();
        adxm_ShutdownUsrVsyncThrd();
        adxm_ShutdownSafeThrd();
        adxm_id_main = GetThreadId();
        ChangeThreadPriority(adxm_id_main, adxm_main_prio_def);
        SVM_SetCbLock(0, 0);
        SVM_SetCbUnlock(0, 0);
        adxm_init_ex = 0;
        SVM_Finish();
    }
}
