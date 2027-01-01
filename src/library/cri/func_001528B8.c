#include "common.h"

void func_00152888(u16 *, u16 *, s32);

void func_001528B8(u16 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    func_00152888(arg0, (u8 *)arg0 + (arg1 * 2), arg3);
    func_00152888(&arg0[arg2], &arg0[arg2 + arg1], arg3);
}
