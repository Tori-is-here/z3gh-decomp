#include "common.h"

typedef struct Object {
    u8 pad_00[0x50];
    s32 unknown_50;
    s32 unknown_54;
} Object;

s32 func_0019EE20(s32, s32 *, s32 *);
s32 func_00176790(s32, s32, s32, s32);

s32 func_0019BB68(s32 arg0)
{
    s32 stack[4];
    s32 temp_s0;
    s32 temp_s1;
    s32 var_v0;
    Object *temp_v1;

    temp_v1 = arg0 + 0x9A0;
    var_v0 = 0;
    temp_s0 = temp_v1->unknown_50;
    temp_s1 = temp_v1->unknown_54;
    if (temp_s0 == -4) {
        return 0;
    }
    func_0019EE20(arg0, stack, &stack[1]);
    if (!(stack[0] >= 0)) {
        return var_v0;
    }
    var_v0 = func_00176790(stack[0], stack[1], temp_s0, temp_s1) == 0;
    return var_v0;
}
