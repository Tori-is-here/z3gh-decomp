#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    u8 *unknown_40;
} Object;

s32 func_0019DDF8(u8 *, s32, s32);

void func_001888E0(Object *arg0, s32 arg1)
{
    u8 *argument;
    argument = arg0->unknown_40;
    if (arg0 != 0) {
        func_0019DDF8(argument, 0x24, arg1);
    }
}
