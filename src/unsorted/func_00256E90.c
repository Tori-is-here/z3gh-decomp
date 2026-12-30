#include "m2c_prelude.h"

extern void (*const D_00409100[])();
extern u8 *D_00428160;

void func_00256E90(u8 *arg0)
{
    if (M2C_FIELD(D_00428160, s8 *, 0x89b5) == 1) {
        return;
    }
    D_00409100[M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x30), u8 **, 0xC), s16 *, 0x10)](
        M2C_FIELD(arg0, u8 **, 0x30));
}
