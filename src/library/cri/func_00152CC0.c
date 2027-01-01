#include "common.h"

void func_00152C10(void *);

extern s16 D_003B78A8;

void func_00152CC0(void)
{
    s16 *var_s0;
    s32 var_s1;

    var_s0 = &D_003B78A8;
    var_s1 = 0xF;
    do {
        if (*var_s0 == 1) {
            func_00152C10(var_s0);
        }
        var_s1 -= 1;
        var_s0 = (s16 *)((u8 *)var_s0 + 0xF4);
    } while (var_s1 >= 0);
}
