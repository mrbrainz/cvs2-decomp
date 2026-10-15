extern int mcRunCmdNo;
int sceMcOpen(int, int, const char *, int);
int sceMcMkdir(int port, int slot, const char *name)
{
    int ret = sceMcOpen(port, slot, name, 0x40);
    if (ret == 0) mcRunCmdNo = 11;
    return ret;
}
