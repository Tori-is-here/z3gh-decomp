#include "m2c_prelude.h"

M2C_UNK func_002B6350();
extern u8 D_00560150[];

s32 func_002B6470(s32 **arg0, u8 *arg1) {
    s32 temp_a1;
    s32 temp_a1_2;
    s32 var_s1;
    s32 var_s0;

    temp_a1 = *M2C_FIELD(arg1, s32 **, 0x2C);
    if (temp_a1 != -1) {
        temp_a1_2 = **arg0;
        func_002B6350((temp_a1 * 0x20E0) + (&(*D_00560150) + (temp_a1_2 * 0x8380)), temp_a1_2);
    } else {
        var_s1 = 0;
        var_s0 = 0;
        do {
            func_002B6350(var_s0 + (&(*D_00560150) + (**arg0 * 0x8380)));
            var_s1 += 1;
            var_s0 += 0x20E0;
        } while (var_s1 < 4);
    }
    return 1;
}
