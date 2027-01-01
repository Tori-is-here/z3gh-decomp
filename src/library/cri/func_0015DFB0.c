#include "common.h"

void func_0015E0F8(s8 *);
void func_0015E2B8();
void memset(s8 *, s32, s32);

void func_0015DFB0(s8 *arg0)
{
    if (arg0 != NULL) {
        func_0015E2B8();
        func_0015E0F8(arg0);
        *arg0 = 0;
        memset(arg0, 0, 0x60);
    }
}
