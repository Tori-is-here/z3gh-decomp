#include "common.h"

void func_0015DBB0(s8 *);
extern s8 D_003C4888;

void func_0015DBF0(void)
{
    s32 var_s1;
    s8 *var_s0;

    var_s0 = &D_003C4888;
    var_s1 = 7;
    do {
        if (*var_s0 == 1) {
            func_0015DBB0(var_s0);
        }
        var_s1 -= 1;
        var_s0 += 0x2F8;
    } while (var_s1 >= 0);
}
