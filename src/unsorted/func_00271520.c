#include "m2c_prelude.h"

extern u8 *D_0042838C;

void func_00271520(s32 arg0, s32 arg1)
{
    u8 *base_07e0;
    s32 var_a1;
    var_a1 = arg1;
    switch (arg0) {
    case 1:
        var_a1 += 0x10;
        break;

    case 2:
        var_a1 += 0x30;
        break;
    }

    base_07e0 = D_0042838C + 0x180;
    if (var_a1) {
        var_a1 = -1;
    }
    *((s32 *)(base_07e0 + 0x10)) = var_a1;
    *((s32 *)(base_07e0 + 8)) = 0;
}
