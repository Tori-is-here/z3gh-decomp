#include "common.h"

s32 func_00188190(void *);
s32 func_0018B740(const char *, ...);
s32 func_00186F38(void *, s32, s32);

extern const char D_0041DC10[];

s32 func_00188788(void *arg0, s32 arg1, s32 arg2)
{
    if (func_00188190(arg0) == 0)
        return func_0018B740(D_0041DC10);
    return func_00186F38(arg0, arg1, arg2);
}
