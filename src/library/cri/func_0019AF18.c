#include "common.h"

s32 func_0019AF70(s32);
s32 func_0019BDC0(void);

extern s32 D_003DEAE4;

void func_0019AF18(void)
{
    s32 *var_s0;
    s32 temp_v0;
    s32 var_s1;

    var_s0 = &D_003DEAE4;
    var_s1 = 7;
    do {
        temp_v0 = *var_s0;
        var_s0 = (s32 *)((u8 *)var_s0 + 4);
        if (temp_v0 != 0) {
            func_0019AF70(temp_v0);
        }
        var_s1 -= 1;
    } while (var_s1 >= 0);
    func_0019BDC0();
}
