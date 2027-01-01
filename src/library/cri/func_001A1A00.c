#include "common.h"

s32 func_0019E0E8(s32, s32);
s32 func_0019FFA8(void *);

s32 func_001A1A00(s32 arg0)
{
    if (func_0019E0E8(arg0, 0xF) == 0) {
        return 1;
    }
    return func_0019FFA8((void *)arg0) != 0;
}
