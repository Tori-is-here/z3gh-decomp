#include "common.h"

extern const char D_0041AD90[];
extern const char D_0041ADC0[];
extern const char D_0041ADF0[];
extern const char D_0041AE18[];
extern char D_00437040[];
extern s32 D_003C9F40;
extern s32 D_003C9F58;

void *memset(void *, s32, u32);
void func_001689B0(void);
void format_deci2_debug_output(const char *, ...);
s32 func_00168588(const char *, char *);
void func_001675D0(s32, const char *);
s32 func_001683F0(void *, char *, s32, s32, s32);
s32 func_00168710(void *, s32);

s32 func_00168BF8(const char *arg0, void *arg1, u32 arg2, s32 arg3)
{
    memset(D_00437040, 0, 0x1000);
    if (D_003C9F40 != 0)
        func_001689B0();
    if (arg0 == NULL || arg1 == NULL || arg2 == 0)
        func_001689B0();
    if (arg0 == NULL)
        return 0;
    if (arg1 == NULL) {
        if (D_003C9F58 == 0)
            format_deci2_debug_output(D_0041AD90, arg1);
        return 0;
    }
    if (arg2 == 0) {
        if (D_003C9F58 == 0)
            format_deci2_debug_output(D_0041ADC0, arg2);
        return 0;
    }
    memset(arg1, 0, arg2);
    if (func_00168588(arg0, D_00437040) == 0) {
        if (D_003C9F58 == 0)
            format_deci2_debug_output(D_0041ADF0, arg0);
        func_001675D0(0, D_0041AE18);
        return 0;
    }
    {
        s32 used = func_001683F0(arg1, D_00437040, 0x1000, arg2 / (arg3 + 9), arg3);
        return arg2 / (arg3 + 9) * 8 + func_00168710(arg1, used) * (arg3 + 1);
    }
}
