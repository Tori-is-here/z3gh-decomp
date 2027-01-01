#include "common.h"

void format_deci2_debug_output(const char *, ...);
s32 func_001683F0(s32, s32, s32, u32, s32);
s32 func_00168710(s32, s32);
void func_001689B0(void);
void *memset(void *, s32, u32);

extern s32 D_003C9F40;
extern s32 D_003C9F58;
extern const char D_0041AD90[];
extern const char D_0041ADC0[];
extern u8 D_00437040[];

s32 func_00168DA8(s32 arg0, s32 arg1, s32 arg2, u32 arg3, s32 arg4)
{
    memset(D_00437040, 0, 0x1000);
    if (D_003C9F40)
        func_001689B0();
    if (!arg0 || !arg2 || !arg1 || !arg3)
        func_001689B0();
    if (!arg0)
        return 0;
    if (!arg2) {
        if (!D_003C9F58)
            format_deci2_debug_output(D_0041AD90, 0);
        return 0;
    }
    if (!arg1 || !arg3) {
        if (!D_003C9F58)
            format_deci2_debug_output(D_0041ADC0, 0);
        return 0;
    }
    return arg3 / (arg4 + 9) * 8 +
           func_00168710(arg2, func_001683F0(arg2, arg0, arg1, arg3 / (arg4 + 9), arg4)) * (arg4 + 1);
}
