#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    u8 pad_10[0x30];
    s32 unknown_40;
} Object;

void func_0019DDF8(s32, s32, s32);

void func_001882B8(Object *arg0, s32 arg1)
{
    s32 temp_a0;

    temp_a0 = arg0->unknown_40;
    if (arg1 == 0) {
        func_0019DDF8(temp_a0, 0xF, 0);
        return;
    }
    if (arg0->unknown_0C == 1) {
        func_0019DDF8(temp_a0, 0xF, 2);
        return;
    }
    func_0019DDF8(temp_a0, 0xF, 1);
}
