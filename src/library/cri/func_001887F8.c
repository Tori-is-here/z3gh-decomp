#include "common.h"

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);
s32 func_00186F50(void *);

extern s32 D_0041DC40;

s32 func_001887F8(void *arg0, s32 arg1)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041DC40, arg1);
        return 0;
    }
    return func_00186F50(arg0);
}
