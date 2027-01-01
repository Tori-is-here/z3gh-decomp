#include "common.h"

s32 func_0018B740(const char *, ...);
s32 func_0019DDF8(void *, s32, s32);

extern const char D_0041DDA0[];

s32 func_00188D30(s32 arg0)
{
    if (arg0 != -1 && arg0 != 0 && arg0 != 1)
        return func_0018B740(D_0041DDA0);
    return func_0019DDF8(NULL, 0x3D, arg0);
}
