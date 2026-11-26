typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK func_001000B8(M2C_UNK);                     /* extern */
M2C_UNK raise(M2C_UNK);                             /* extern */

void abort(void) {
loop_1:
    raise(6);
    func_001000B8(1);
    goto loop_1;
}
