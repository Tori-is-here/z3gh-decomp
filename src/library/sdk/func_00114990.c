#include "common.h"

s32 func_00114800(void *, s32, void *);
void func_00114918(void);

void func_00109EA0(s32, s32, s32);
extern s32 D_003A3460;

void func_00114990(void *arg0, s32 arg1, void *arg2)
{
    s32 temp_s0;

    temp_s0 = func_00114800(arg0, arg1, arg2);
    func_00114918();
    func_00109EA0(temp_s0, arg1, D_003A3460 + 4);
}
