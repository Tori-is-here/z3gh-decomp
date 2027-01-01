#include "common.h"

s32 iSignalSema(s32);

s32 func_0010B518(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    iSignalSema(arg3);
    __asm__ volatile("sync\n\tei");
    return 0;
}
