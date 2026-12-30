#include "m2c_prelude.h"

M2C_UNK func_0020B650();
extern u8 *D_00428160;
extern M2C_UNK D_0051E750[];

void func_002112E0(s32 arg0)
{
    u8 *temp_a0;
    u8 *temp_s0;
    u8 **new_var2;
    u8 *var_v1;
    temp_s0 = (temp_a0 = D_0051E750) + arg0 * 0x2140;
    if (D_00428160 != 0) {
        var_v1 = (u8 *)(*((s32 *)(D_00428160 + 0x892C)));
    } else {
        var_v1 = 0;
    }
    new_var2 = temp_s0 + 0x0;
    if (var_v1 != 0) {
        return;
    } else {
        if (new_var2[0x83A] == 0) {
            return;
        }
        func_0020B650(new_var2[0x83A]);
        if (*((s32 *)(new_var2[0x83A] + 0x38)) < 0) {
            new_var2[0x83A] = 0;
        }
    }
}
