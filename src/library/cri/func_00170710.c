#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
} Object;

typedef struct Object2 {
    u32 unknown_00;
    s32 unknown_04;
} Object2;

s32 strncmp_001287D8(const char *, const char *, u32);
s32 func_001705C8(void *);
void func_001706D8(s32, u8 *);

s32 func_00170710(Object2 *arg0, s8 *arg1, s8 *arg2, Object *arg3)
{
    s32 temp_s1;
    s32 var_v0;
    u32 temp_s4;
    u32 temp_v0;
    u32 var_s0;

    arg3->unknown_00 = 0;
    arg3->unknown_04 = 0;
    temp_v0 = arg0->unknown_00;
    temp_s4 = temp_v0 + arg0->unknown_04;
    var_s0 = temp_v0;
    goto loop_4;
block_1:
    if (arg2 != 0) {
        var_v0 = strncmp_001287D8((s8 *)var_s0, arg2, 7);
        if (var_v0 == 0) {
            return var_v0;
        }
    }
    var_s0 = var_s0 + func_001705C8(var_s0 + 8) + 0x10;
loop_4:
    temp_s1 = var_s0 < temp_s4;
    if (temp_s1 != 0) {
        if (strncmp_001287D8((s8 *)var_s0, arg1, 7) != 0) {
            goto block_1;
        }
        func_001706D8(var_s0, arg3);
    }
    var_v0 = ((temp_s1 != 0) ? var_s0 : 0);
    return var_v0;
}
