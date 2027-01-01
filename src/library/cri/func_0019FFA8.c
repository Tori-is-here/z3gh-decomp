#include "common.h"

typedef struct Object {
    u8 pad_00[0x270];
    s32 unknown_270;
    s32 unknown_274;
} Object;

typedef struct Object2 {
    u8 pad_00[0x94C];
    s32 unknown_94C;
} Object2;

s32 func_0019EE20(s32, s32 *, s32 *);
s32 func_00176790(s32, s32, s32, s32);

s32 func_0019FFA8(Object2 *arg0)
{
    s32 stack[4];
    s32 temp_s0;
    s32 temp_s1;
    s32 var_v0;
    Object *temp_v1;

    temp_v1 = (u8 *)arg0 + 0xCC0;
    temp_s1 = temp_v1->unknown_270;
    temp_s0 = temp_v1->unknown_274;
    if (!(arg0->unknown_94C != 0)) {
        return 1;
    }
    var_v0 = 0;
    if (temp_s1 == -5) {
        return var_v0;
    }
    func_0019EE20(arg0, stack, &stack[1]);
    var_v0 = func_00176790(temp_s1 + ((temp_s0 * 0x7D0) / 59940), temp_s0, stack[0], stack[1]) != 0;
    return var_v0;
}
