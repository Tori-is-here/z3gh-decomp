#include "m2c_prelude.h"

extern void *D_0042847C;

void func_002A7430(s32 arg0)
{
    void *new_var;
    new_var = D_0042847C;
    if (arg0 == 0) {
        *((s32 *)(((s8 *)D_0042847C) + 0x40)) = arg0;
    } else {
        *((s32 *)(((s8 *)new_var) + 0x40)) = -1;
    }
}
