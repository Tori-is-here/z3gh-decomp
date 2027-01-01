#include "common.h"

s32 func_0018B740(const char *, ...);

extern const char D_0041DE48[];

s32 func_001891A0(s32 arg0)
{
    s32 result = 1;

    switch (arg0) {
    case 0:
        result = 0;
        break;
    case 1:
        break;
    default:
        func_0018B740(D_0041DE48);
        break;
    }
    return result;
}
