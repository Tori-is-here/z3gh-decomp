#include "common.h"

s32 func_00188E28(void *);
void func_00188E50(s32, void *, s32 *);
void func_001A45E8(u8 *, u8 *, s32, s32);

void func_00189DA0(void *arg0, void *arg1, s32 arg2, s32 arg3)
{
    s32 stack[36];
    s32 temp_s1;

    temp_s1 = func_00188E28(arg0);
    func_00188E50(arg0, arg1, stack);
    func_001A45E8(temp_s1, stack, arg2, arg3);
}
