#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_0019DDF8(s32, s32, s32);

void func_001888A0(Object *arg0, s32 arg1)
{
    s32 temp_a0;

    temp_a0 = arg0->unknown_40;
    if (arg1 == 1) {
        func_0019DDF8(temp_a0, 0x27, 1);
        return;
    }
    func_0019DDF8(temp_a0, 0x27, 0);
}
