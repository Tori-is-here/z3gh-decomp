#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    u8 *unknown_40;
} Object;

void func_0019C830(u8 *, s32);

s32 func_001885C8(Object *arg0)
{
    s32 stack[8];

    func_0019C830(arg0->unknown_40, stack);
    return stack[1] + stack[3];
}
