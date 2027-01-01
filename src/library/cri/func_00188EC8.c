#include "common.h"

s32 func_0018B740(const char *, ...);

extern const char D_0041DDD0[];

s32 func_00188EC8(u32 arg0)
{
    s32 result;

    switch (arg0) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default:
        func_0018B740(D_0041DDD0);
        result = 3;
        break;
    }
    return result;
}
