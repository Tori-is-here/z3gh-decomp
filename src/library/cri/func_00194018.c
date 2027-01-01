#include "common.h"

typedef struct Output {
    u8 *unknown_00;
    u8 *unknown_04;
    u8 *unknown_08;
    s16 unknown_0C;
    s16 unknown_0E;
} Output;

void func_00194018(u8 *arg0, s32 arg1, s32 arg2, Output *arg3)
{
    s32 pitch = ((arg1 + 15) / 16 * 16 + 63) / 64;
    s32 half = ((arg1 + 15) / 16 * 8 + 63) / 64;
    s32 rows = (arg2 + 15) / 16;

    arg3->unknown_0E = pitch * 64;
    arg3->unknown_08 = arg0;
    arg3->unknown_0C = half * 64;
    arg3->unknown_00 = arg0 + pitch * rows * 1024;
    arg3->unknown_04 = arg3->unknown_00 + half * rows * 512;
}
