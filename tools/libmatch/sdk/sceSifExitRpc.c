extern int _sceSifInitCheck;
void sceSifExitCmd(void);

void sceSifExitRpc(void) {
    sceSifExitCmd();
    _sceSifInitCheck = 0;
}
