#include "common.h"

void func_0016BB18(s8 *);
extern s8 D_003CA780;

void func_0016B188(void)
{
    s32 var_s1;
    s8 *var_s0;

    var_s0 = &D_003CA780;
    var_s1 = 0x1F;
    do {
        if (*var_s0 == 1) {
            func_0016BB18(var_s0);
        }
        var_s1 -= 1;
        var_s0 += 0x238;
    } while (var_s1 >= 0);
}
