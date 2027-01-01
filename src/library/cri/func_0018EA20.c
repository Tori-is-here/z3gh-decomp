#include "common.h"

void func_0018EA20(s32 *arg0, s32 *arg1, s32 arg2)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 size = arg1[i];
        arg0[i] = arg2;
        arg2 += size;
    }
}
