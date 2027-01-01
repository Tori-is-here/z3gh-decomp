#include "common.h"

void *memset(void *, s32, u32);

void func_0015BDC0(s8 *arg0)
{
    if (arg0 != NULL) {
        *arg0 = 0;
        memset(arg0, 0, 0x90U);
    }
}
