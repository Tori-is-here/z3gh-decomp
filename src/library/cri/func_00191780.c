#include "common.h"

s32 func_001A1FE8(void *, u8, s32 *);

s32 func_00191780(void *arg0, s32 arg1, s32 arg2)
{
    s32 found;

    for (; arg1 <= arg2; arg1++)
        if (func_001A1FE8(arg0, arg1, &found) != 0 && found != 0)
            return arg1;
    return 0;
}
