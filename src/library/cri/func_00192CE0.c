#include "common.h"

s32 func_0019E0E8(void *, s32);
void func_00193710(void *, s32 *, s32 *);

s32 func_00192CE0(void *arg0, s32 arg1)
{
    s32 first;
    s32 second;
    s32 result;
    s32 kind = func_0019E0E8(arg0, 59);

    switch (kind) {
    case 0:
        break;
    case 1:
        return arg1;
    case 2:
        func_00193710(arg0, &first, &second);
        if (second >= 2)
            return kind;
        return arg1;
    default:
        break;
    }
    return arg1;
}
