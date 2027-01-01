#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C];
    s32 unknown_1C;
    s32 unknown_20;
} Object;

void func_00192010(s32);
s32 func_0019B6C0(void *);
s32 func_0019AAE8(void *, u32);
s32 func_0019B840(s32);
void func_00192028();

s32 func_0019B610(void *arg0)
{
    s32 stack[4];
    s32 var_s2;
    s32 var_v0;
    Object *temp_s1;

    temp_s1 = arg0 + 0x94C;
    func_00192010(stack);
    var_s2 = 0;
    if (temp_s1->unknown_1C == 0) {
        if (func_0019B6C0(arg0) != 0) {
            temp_s1->unknown_1C = 1;
            temp_s1->unknown_20 = (temp_s1->unknown_20 + 1);
            var_v0 = func_0019AAE8(arg0, 1);
            goto block_5;
        }
    } else if (func_0019B840(arg0) != 0) {
        temp_s1->unknown_1C = 0;
        var_v0 = func_0019AAE8(arg0, 0);
    block_5:
        var_s2 = var_v0;
    }
    func_00192028(stack);
    return var_s2;
}
