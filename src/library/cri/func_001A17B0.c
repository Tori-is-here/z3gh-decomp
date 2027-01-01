#include "common.h"

void func_001A1828(s32);
void func_0018F0B8(u8 *, s32, s32, void *);

void func_001A17B0(u8 *arg0, s32 *arg1, s32 arg2)
{
    s32 var_s0;
    s32 var_s1;

    var_s0 = (u8 *)arg1 + 4;
    var_s1 = 0;
    *arg1 = 0;
    do {
        func_001A1828(var_s0);
        func_0018F0B8(arg0, arg2, var_s1, var_s0);
        var_s0 += 0x10;
        var_s1 += 1;
    } while (var_s1 < 3);
}
