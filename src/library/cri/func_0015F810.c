#include "common.h"

void ADXT_Destroy(s8 *);
extern s8 D_003BB418;

void func_0015F810(void)
{
    s32 var_s1;
    s8 *var_s0;

    var_s0 = &D_003BB418;
    var_s1 = 0xF;
    do {
        if (*var_s0 == 1) {
            ADXT_Destroy(var_s0);
        }
        var_s1 -= 1;
        var_s0 += 0xC4;
    } while (var_s1 >= 0);
}
