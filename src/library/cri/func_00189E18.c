#include "common.h"

void func_001A4608(u8 *, s32, s32, s32);
s32 func_00188E28(void *);

void func_00189E18(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    func_001A4608(func_00188E28(arg0), arg1, arg2, arg3 == 1);
}
