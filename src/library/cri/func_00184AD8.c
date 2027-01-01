#include "common.h"

void func_00184A48(void *, s32);

void func_00184AD8(void *arg0)
{
    s32 *var_s0;
    s32 temp_a1;
    s32 var_s2;

    var_s0 = arg0 + 0x290;
    var_s2 = 0x1F;
    do {
        temp_a1 = *var_s0;
        if (temp_a1 != 0) {
            func_00184A48(arg0, temp_a1);
            *var_s0 = 0;
        }
        var_s2 -= 1;
        var_s0 = (s32 *)((u8 *)var_s0 - 4);
    } while (var_s2 >= 0);
}
