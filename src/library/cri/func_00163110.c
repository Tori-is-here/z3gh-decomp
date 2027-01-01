#include "common.h"

void func_00163018(void *);

extern s32 D_003C79C8;

void func_00163110(void)
{
    s32 *var_s0;
    s32 var_s1;

    var_s0 = &D_003C79C8;
    var_s1 = 0xF;
    do {
        if (*var_s0 == 1) {
            func_00163018(var_s0);
        }
        var_s1 -= 1;
        var_s0 = (s32 *)((u8 *)var_s0 + 0x3C);
    } while (var_s1 >= 0);
}
