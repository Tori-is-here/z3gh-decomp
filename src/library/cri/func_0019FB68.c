#include "common.h"

typedef struct Object {
    u8 pad_00[0x38];
    s32 unknown_38;
    u8 pad_3C[0x74];
    s32 unknown_B0;
} Object;

s32 func_0019FCF0(s32, s32, s32, s32, s32);

s32 func_0019FB68(s32 arg0, s32 arg1, s32 arg2)
{
    s32 stack[4];
    Object *temp_a3;

    temp_a3 = arg0 + 0x9A0;
    if (!(temp_a3->unknown_38 == 0)) {
        return 1;
    }
    func_0019FCF0(arg0, arg1, arg2, stack, temp_a3->unknown_B0);
    return stack[0];
}
