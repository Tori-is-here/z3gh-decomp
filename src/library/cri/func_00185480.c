#include "common.h"

s32 func_0018B740(const char *, ...);

extern const char D_0041D120[];

s32 func_00185480(u32 arg0)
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
    case 4:
        result = 4;
        break;
    default:
        func_0018B740(D_0041D120);
        result = 1;
        break;
    }
    return result;
}
