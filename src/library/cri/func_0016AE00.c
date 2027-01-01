#include "common.h"

void func_0016B0C0();
void memset(s8 *, s32, s32);

void func_0016AE00(s8 *arg0)
{
    if (arg0 != NULL) {
        func_0016B0C0();
        *arg0 = 0;
        memset(arg0, 0, 0x238);
    }
}
