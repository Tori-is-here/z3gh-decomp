#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_001940A8(s32, s32, s32);

void func_00188860(Object *arg0, s32 arg1)
{
    s32 temp_a0;

    temp_a0 = arg0->unknown_40;
    if (arg1 == 1) {
        func_001940A8(temp_a0, 4, 1);
        return;
    }
    func_001940A8(temp_a0, 4, 0);
}
