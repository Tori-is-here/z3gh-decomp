#include "common.h"

void func_0015AD68(s8 *);
extern s8 D_003C3DF0;

void func_0015B090(void)
{
    s32 var_s1;
    s8 *var_s0;

    var_s0 = &D_003C3DF0;
    var_s1 = 0xF;
    do {
        if (*var_s0 == 1) {
            func_0015AD68(var_s0);
        }
        var_s1 -= 1;
        var_s0 += 0xA8;
    } while (var_s1 >= 0);
}
