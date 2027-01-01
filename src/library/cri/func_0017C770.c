#include "common.h"

void func_00176C48(s32, s32);
s32 func_0017C8D0();

void func_0017C770(s32 *arg0)
{
    if (func_0017C8D0() != 0) {
        func_00176C48(0, 0xFF030201);
        return;
    }
    *arg0 = 1;
}
