#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_002F55B0 (.L002EB268). */

M2C_UNK dispatch_character_state_action();
extern M2C_UNK D_00410650[];
extern s32 D_00428160;
extern u8 *D_00428538;

s32 func_002F55B0(void)
{
    s8 *new_var3;
    s32 temp_a0;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 var_v0;
    s8 *new_var;
    u8 *temp_a2;
    s8 *new_var2;
    s8 *temp_s0;
    u8 *temp_v1_2;
    s32 result;
    new_var = D_00428538;
    if (D_00428538 == 0) {
        return 1;
    } else {
        if (*((s8 *)(*((u8 **)(new_var + 0x18)))) & 4 && *((s32 *)(new_var + 0xC)) == -1) {
            result = 1;
        } else {
            temp_v1 = *((s32 *)(new_var + 0xC));
            if (temp_v1 != -1) {
                ((M2C_UNK (*)())(*((s32 *)((temp_s0 = D_00410650) + temp_v1 * 4))))();
            }
            temp_a2 = *((u8 **)(new_var + 0x18));
            temp_v1_2 = (s8 *)temp_a2;
            if (*((s8 *)(temp_v1_2 + 3)) < 0) {
                temp_v1_2 = (unsigned char *)(D_00428160 + *((s8 *)(temp_v1_2 + 1)) * 0x2030);
                temp_a0 = *((s32 *)(temp_v1_2 + 0x13A0));
                new_var2 = temp_v1_2 + 0x830;
                if (temp_a0 == 0x2D8) {
                    var_v0 = 0;
                } else {
                    var_v0 = *((s32 *)(new_var2 + 0xC64));
                }
                new_var3 = new_var2;
                if (var_v0 != 0) {
                    temp_v1_3 = *((s16 *)(((u8 *)(*((s8 *)(*((u8 **)(new_var + 0x18)) + 1)) * 2)) +
                                          *((s32 *)(new_var + 0x14)) + 8)) +
                                0x2D8;
                    if (temp_a0 !=
                        *((s16 *)(*((s8 *)(temp_a2 + 1)) * 2 + *((s32 *)(new_var + 0x14)) + 8)) + 0x2D8) {
                        *((s16 *)(new_var3 + 0xCB4)) = 1;
                        *((s32 *)(new_var3 + 0xB70)) = temp_v1_3;
                        *((s16 *)(new_var3 + 0xCB6)) = 1;
                        dispatch_character_state_action(new_var2, 0xF, temp_a2);
                        *((s32 *)(new_var3 + 0xCA4)) = 0x3DCCCCCD;
                        *((s32 *)(new_var3 + 0xCA8)) = 0x3D4CCCCD;
                    }
                }
            }
            result = 0;
        }
    }
    return result;
}
