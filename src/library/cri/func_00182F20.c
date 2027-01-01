#include "common.h"

s32 func_0018B740(const char *, ...);

extern const char D_0041CAB8[];

s32 func_00182F20(s32 arg0)
{
    s32 result;

    if (arg0 == 1)
        result = 1;
    else if (arg0 == 0)
        result = 2;
    else if (arg0 == 2)
        result = 2;
    else if (arg0 == 3)
        result = 3;
    else {
        func_0018B740(D_0041CAB8);
        result = 3;
    }
    return result;
}
