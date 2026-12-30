#include "m2c_prelude.h"

M2C_UNK func_002B5D80();
extern u8 D_005713F0[];

s32 func_002B5EE0(s32 **arg0, u8 *arg1) {
    s32 temp_a1;
    s32 temp_a1_2;
    s32 var_s1;
    s32 var_s0;

    temp_a1 = *M2C_FIELD(arg1, s32 **, 0x2C);
    if (temp_a1 != -1) {
        temp_a1_2 = **arg0;
        func_002B5D80((temp_a1 * 0x28) + (&(*D_005713F0) + (temp_a1_2 * 0xA0)), temp_a1_2);
    } else {
        var_s1 = 0;
        var_s0 = 0;
        do {
            func_002B5D80(var_s0 + (&(*D_005713F0) + (**arg0 * 0xA0)));
            var_s1 += 1;
            var_s0 += 0x28;
        } while (var_s1 < 4);
    }
    return 1;
}
