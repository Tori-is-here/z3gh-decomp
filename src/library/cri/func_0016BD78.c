#include "common.h"

void func_0016BD70(s8 *);
extern s8 D_003CEEF8;

void func_0016BD78(void)
{
    s32 var_s1;
    s8 *var_s0;

    var_s0 = &D_003CEEF8;
    var_s1 = 0x27;
    do {
        if (*var_s0 != 0) {
            func_0016BD70(var_s0);
        }
        var_s1 -= 1;
        var_s0 += 0x38;
    } while (var_s1 >= 0);
}
