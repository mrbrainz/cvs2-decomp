/* scemcinit/mcHearAlarm ee-gcc2.9-991111 -O2 -G0 */
int iWakeupThread(int);

void mcHearAlarm(int id, unsigned short time, void *arg) {
    iWakeupThread((int)arg);
    __asm__("sync.l; ei");
}
