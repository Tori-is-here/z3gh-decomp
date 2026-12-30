#include "m2c_prelude.h"

M2C_UNK func_0020BA90(s32 arg0);
extern u8 *D_0051E650[];
extern M2C_UNK D_0051E6D0[];

void func_00217500(s16 arg0, s16 arg1, s16 arg2)
{
    u8 *new_var;
    s32 temp_v1;
    u8 *var_s4;
    var_s4 = D_0051E650[0];
    if (var_s4 != D_0051E6D0) {
        do {
            if ((arg0 == -1 || *((s16 *)(var_s4 + 0x1C)) == arg0) && *((s16 *)(var_s4 + 0x1E)) & arg1) {
                new_var = var_s4 + 0x20;
                if (*((s16 *)(var_s4 + 0x68)) == arg2) {
                    temp_v1 = *((s32 *)(var_s4 + 0x10));
                    if (((void *)temp_v1) != 0) {
                        func_0020BA90(temp_v1);
                    } else {
                        if (*((s32 *)(new_var + 0x34)) > 0) {
                            *((s32 *)(var_s4 + 8)) = -1;
                            temp_v1 = *((s32 *)(var_s4 + 0xC));
                            if (temp_v1 > 0) {
                                ((M2C_UNK (*)(u8 *))temp_v1)(var_s4);
                            }
                            *((s16 *)(new_var + 0x4A)) = 0;
                        }
                    }
                    *((s16 *)(new_var + 0x48)) = 0;
                }
            }
            var_s4 = *((u8 **)var_s4);
        } while (var_s4 != D_0051E6D0);
    }
}
