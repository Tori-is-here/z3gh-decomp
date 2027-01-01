#include "common.h"

s32 func_0019AE30(void *);

extern void *D_003DEAE4;

s32 func_0019AE58(void)
{
    s32 var_s1;
    s32 var_v0;
    void **var_s0;
    void *temp_v0;

    var_s0 = &D_003DEAE4;
    var_s1 = 0;
loop_1:
    temp_v0 = *var_s0;
    var_s0 = (void **)((u8 *)var_s0 + 4);
    if ((temp_v0 == 0) || (var_v0 = func_0019AE30(temp_v0), (var_v0 != 0))) {
        var_s1 += 1;
        if (var_s1 >= 8) {
            var_v0 = 1;
        } else {
            goto loop_1;
        }
    }
    return var_v0;
}
