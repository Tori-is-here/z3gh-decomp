#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_0019DDF8(s32, s32, s32);

void func_00188170(Object *arg0, s32 arg1) { func_0019DDF8(arg0->unknown_40, 0x2C, arg1); }
