#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C70];
    s32 unknown_1C70;
} Object;

s32 func_00199EC0();
s32 func_0019A210(s32, s32, s32);

s32 func_0019A458(Object *arg0, s32 arg1, s32 arg2)
{
    if (func_00199EC0() == 0) {
        return arg2;
    }
    return func_0019A210(arg0->unknown_1C70 + 0x1038, arg1, arg2);
}
