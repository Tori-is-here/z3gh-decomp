#include "common.h"

typedef struct Object {
    u8 pad_00[0x38];
    void *unknown_38;
} Object;

typedef struct Object2 {
    s32 unknown_00;
    s32 unknown_04;
} Object2;

typedef struct Object3 {
    u8 pad_00[0x17C];
    s32 unknown_17C;
} Object3;

typedef struct Object4 {
    u8 pad_00[0x40];
    s32 unknown_40;
    s32 unknown_44;
} Object4;

s32 func_00185FB0(void);

void func_00184FB8(Object3 *arg0, Object *arg1, Object4 *arg2)
{
    s32 var_s0;
    s32 var_s1;
    s32 var_s3;
    s32 var_s4;
    Object2 *temp_v0;
    var_s3 = (u8 *)arg0 + 0x164;
    temp_v0 = arg1->unknown_38;
    var_s0 = temp_v0->unknown_00;
    var_s4 = arg0->unknown_17C;
    var_s1 = temp_v0->unknown_04;
    if ((func_00185FB0() != 1) || (var_s4 == var_s3)) {
        arg2->unknown_40 = 0;
        arg2->unknown_44 = 0;
        return;
    }
    if ((var_s0 != 0) && (var_s1 >= 5)) {
        var_s0 += 4;
        var_s1 -= 4;
    }
    arg2->unknown_40 = var_s0;
    arg2->unknown_44 = var_s1;
}
