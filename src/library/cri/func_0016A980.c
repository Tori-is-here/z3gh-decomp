#include "common.h"

extern const char D_0041B2A8[];
extern const char D_0041B2D8[];
extern const char D_0041B308[];
extern const char D_0041B330[];
extern char D_00438040[];
extern s32 D_003CA500;
extern s32 D_003CA514;

void *memset(void *, s32, u32);
void func_0016A908(void);
void func_0016A6D8(void);
void format_deci2_debug_output(const char *, ...);
s32 func_0016A388(const char *, char *);
void func_00169110(s32, const char *);
s32 func_0016A1E8(void *, char *, s32, s32);
s32 func_0016A4E8(void *, s32);

s32 func_0016A980(const char *arg0, void *arg1, u32 arg2, s32 arg3)
{
    memset(D_00438040, 0, 0x1000);
    if (D_003CA500 == 0)
        func_0016A908();
    func_0016A6D8();
    if (arg0 == NULL)
        return 0;
    if (arg1 == NULL) {
        if (D_003CA514 == 0)
            format_deci2_debug_output(D_0041B2A8, arg1);
        return 0;
    }
    if (arg2 == 0) {
        if (D_003CA514 == 0)
            format_deci2_debug_output(D_0041B2D8, arg2);
        return 0;
    }
    memset(arg1, 0, arg2);
    if (func_0016A388(arg0, D_00438040) == 0) {
        if (D_003CA514 == 0)
            format_deci2_debug_output(D_0041B308, arg0);
        func_00169110(0, D_0041B330);
        return 0;
    }
    return arg2 / (arg3 + 9) * 8 +
           func_0016A4E8(arg1, func_0016A1E8(arg1, D_00438040, arg2 / (arg3 + 9), arg3)) * ++arg3;
}
