#include "m2c_prelude.h"
#include "vu_inline.h"

M2C_UNK dispatch_character_state_action();
extern s32 D_00428160;

s32 apply_character_animation_state_parameter_script_action(u8 *arg0, u8 *arg1)
{
    s32 temp_s1;
    int new_var2;
    s32 new_var;
    u8 *temp_s0;
    u8 *temp_v1;
    temp_v1 = *((u8 **)(arg1 + 0x2C));
    temp_s1 = *((s32 *)temp_v1);
    new_var = *((s32 *)(temp_v1 + 4));
    if (!D_00428160 && !D_00428160 && !D_00428160) {
    }
    new_var2 = *((s32 *)(temp_v1 + 8)) * 4;
    temp_s0 = *((u8 **)(((s8 *)(new_var2 + D_00428160)) + 0x8974));
    if (*((s16 *)(temp_s0 + 0xCAC)) != 0x12) {
        *((s16 *)(temp_s0 + 0xCB4)) = new_var;
        if (*(((s8 *)temp_s0) + 0x1FF9) != 0 && *(((s8 *)temp_s0) + 0x1FF8) <= -1) {
            dispatch_character_state_action(temp_s0, 0x10);
        } else {
            {
                u8 *vu_ptr0 = temp_s0 + 0xD0;
                asm {
                    sqc2 vf0, 0(vu_ptr0)
                }
            }
            dispatch_character_state_action(temp_s0, 0x12);
        }
    }
    *((f32 *)(temp_s0 + 0x18A8)) = temp_s1 * 3;
    return 1;
}
