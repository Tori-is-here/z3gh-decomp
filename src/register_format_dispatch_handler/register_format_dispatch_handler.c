#include "m2c_prelude.h"

s32 strcmp_00128290();
M2C_UNK strcpy_001283D8();
extern M2C_UNK D_003A6AC0[];
extern s32 D_00427900;

s32 register_format_dispatch_handler(s32 arg0, s32 arg1) {
    s8 *var_s0;

    if (D_00427900 >= 0x1F) {
        return -1;
    }
    var_s0 = &(*D_003A6AC0);
loop_3:
    if (strcmp_00128290(var_s0 + 4, arg0) == 0) {
        return 0;
    }
    var_s0 += 8;
    if (M2C_FIELD(var_s0, s32 *, 0) == 0) {
        strcpy_001283D8(var_s0 + 4, arg0);
        M2C_FIELD(var_s0, s32 *, 0) = arg1;
        M2C_FIELD(var_s0, s32 *, 8) = 0;
        D_00427900 += 1;
        return 1;
    }
    goto loop_3;
}
