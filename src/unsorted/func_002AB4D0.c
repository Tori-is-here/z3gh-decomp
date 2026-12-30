#include "m2c_prelude.h"

M2C_UNK func_002A7BE0();
s32 func_002A7DB0();
extern M2C_UNK D_0055FCE0[];

s32 func_002AB4D0(s32 **arg0) {
    s32 temp_s2;
    register s32 var_s1;
    register s32 temp_v0;
    u8 *var_s2;

    temp_s2 = **arg0;
    temp_v0 = func_002A7DB0();
    var_s1 = 0;
    if (0 < temp_v0) {
        var_s2 = (u8 *)&(*D_0055FCE0) + (temp_s2 * 240);
        do {
            func_002A7BE0(var_s1, M2C_FIELD(var_s2, s32 *, 4), ((var_s1 + 1) << 8) + 0x800000);
            var_s1 += 1;
            var_s2 += 0x18;
        } while (var_s1 < temp_v0);
    }
    return 1;
}
