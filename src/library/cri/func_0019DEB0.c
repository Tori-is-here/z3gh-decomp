#include "common.h"

void func_0019DF20(s32, s32, s32);

extern s32 D_003DEAE4;

void func_0019DEB0(s32 arg0, s32 arg1)
{
    s32 *var_s1;
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 7;
    var_s1 = &D_003DEAE4;
    do {
        temp_v0 = *var_s1;
        var_s1 = (s32 *)((u8 *)var_s1 + 4);
        if (temp_v0 != 0) {
            func_0019DF20(temp_v0, arg0, arg1);
        }
        var_s0 -= 1;
    } while (var_s0 >= 0);
}
