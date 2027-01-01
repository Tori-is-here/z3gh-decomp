#include "common.h"

s32 func_00154450(s32, s32, s32, s32);
s32 func_0015B800(s32, s32, s32);

static inline s32 padding(s32 block, s32 samples)
{
    s32 left = block - samples % block;

    return left % block;
}

void func_0015B830(s32 arg0, s32 arg1, u32 arg2, s32 *arg3, s32 *arg4, s32 *arg5, s32 *arg6)
{
    u32 block = arg0 == 1 ? 64 : 32;
    s32 blocks;
    s32 header;
    s32 page;
    s32 left;
    *arg4 = padding(block, arg1);
    blocks = (arg1 + *arg4) / 32 * arg0 * 18;
    header = func_00154450(1, 0, 4, 4);
    page = 2048;
    left = (page - (blocks + header + 4) % 2048) % 2048;
    *arg3 = header + left;
    *arg5 = func_0015B800(arg0, *arg3, arg1 + *arg4);
    *arg6 = func_0015B800(arg0, *arg3, arg2 + *arg4);
}
