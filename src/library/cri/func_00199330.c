#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
} Object;

s32 func_00199330(Object *arg0, s32 arg1)
{
    if (arg1 == ((arg0->unknown_08 * 0x10 + arg0->unknown_04 + 0x10) & 0x0FFFFFFF))
        return 0;
    return (arg1 - arg0->unknown_00) / 0x800;
}
