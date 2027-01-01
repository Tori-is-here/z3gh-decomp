#include "common.h"

char *strncpy_00128990(char *, const char *, u32);
s32 sprintf_00127DD8(s8 *, s8 *, ...);
s32 func_00128160(s32, s32);
s32 func_001A5B08(s32, s32);

extern s8 D_0041F6C8;
extern s8 D_0041F6D8;
extern s8 D_0041F6E0;
extern s32 D_0041F6E8;

void func_001A5A78(s8 *arg0, s32 arg1, s32 arg2)
{
    s32 stack[4];
    s8 *temp_s0;

    strncpy_00128990(arg0, &D_0041F6C8, 8);
    sprintf_00127DD8(stack, &D_0041F6D8, 0x13);
    temp_s0 = arg0 + 0x10;
    func_00128160(arg0, stack);
    strncpy_00128990(temp_s0, &D_0041F6E0, 2);
    func_001A5B08(temp_s0, arg2);
    func_00128160(temp_s0, (s32)&D_0041F6E8);
}
