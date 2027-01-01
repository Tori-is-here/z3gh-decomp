#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_0019C8A0(s32, s32, s32);

void func_00186630(Object *arg0, s32 arg1, s32 arg2)
{
    s32 argument;
    argument = arg0->unknown_40;
    if (arg1 >= 0) {
        func_0019C8A0(argument, arg1, arg2);
    }
}
