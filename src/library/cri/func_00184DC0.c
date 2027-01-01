#include "common.h"

s32 func_00185B70(void *);
s32 func_00185330(void *);
s32 func_0018A0D0(void *);
void func_00189518(void *, s32);

void func_00184DC0(void *arg0)
{
    s32 one = 1;
    s32 state;
    s32 ready = func_00185B70(arg0) == one;

    state = func_00185330(arg0);
    if (state == one)
        ready = func_0018A0D0(arg0) == state;
    func_00189518(arg0, ready);
}
