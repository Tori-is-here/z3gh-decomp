#include "common.h"

s32 func_001A2820(void *, s32 *);

s32 func_00185740(void *arg0)
{
    s32 stack[4];
    if (func_001A2820(arg0, stack) != 0) {
        return stack[0];
    }
    return -1;
}
