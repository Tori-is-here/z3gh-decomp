#include "common.h"

s32 func_00114800(const char *, s32, void *);
void func_00114918(void);
s32 func_00109EB0(s32, s32, s32, s32);

extern const char D_00414FF0[];
extern s32 D_003A3460;

s32 func_00114920(s32 arg0, s32 arg1, s32 arg2, void *arg3)
{
    func_00114800(D_00414FF0, arg2, arg3);
    func_00114918();
    return func_00109EB0(arg0, arg1, arg2, D_003A3460 + 4);
}
