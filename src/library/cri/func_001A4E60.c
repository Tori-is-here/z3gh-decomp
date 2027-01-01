#include "common.h"

typedef struct Table {
    s32 words[256];
} Table;

void func_001A4E60(s32 arg0, s32 arg1, s32 arg2, s32 *arg3)
{
    s32 i;

    if (arg2 == (s32)0x80000000)
        arg2 = 0x7FFFFFFF;
    if (arg1 == (s32)0x80000000)
        arg1 = 0x7FFFFFFF;
    for (i = 0; i < 9; i++)
        arg3[i] = 0;
    for (; i < 17; i++)
        arg3[i] = arg1;
    if (arg1 == arg2) {
        for (i = 17; i < 224; i++)
            arg3[i] = arg1;
    } else {
        for (i = 17; i < 224; i++)
            arg3[i] = (u32)(arg2 - arg1) / 207 * (i - 17) + arg1;
    }
    for (i = 224; i < 240; i++)
        arg3[i] = arg2;
    for (i = 240; i < 256; i++)
        arg3[i] = 0x7FFFFFFF;
}
