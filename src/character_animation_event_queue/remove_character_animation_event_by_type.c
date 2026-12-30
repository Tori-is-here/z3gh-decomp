#include "m2c_prelude.h"

void remove_character_animation_event_by_type(u8 *arg0, unsigned int arg1)
{
    s32 temp_a2;
    s8 *new_var;
    s8 *new_var2;
    u8 *temp_a2_2;
    u8 *temp_a2_3;
    u8 *temp_a3;
    u8 *var_v1;
    if (*(((s8 *)arg0) + 0x1A8) <= 0) {
        return;
    }
    var_v1 = *((u8 **)(arg0 + 0x1A0));
loop_2:
    temp_a3 = *((u8 **)(var_v1 + 0x20));

    if (*(((s8 *)temp_a3) + 2) == arg1) {
        temp_a2 = *((u16 *)(temp_a3 + 8)) & 0x10F;
        switch (temp_a2) {
        case 0x1:
            *(arg0 + 0x1A9) = *(((s8 *)arg0) + 0x1A9) - 1;
            break;

        case 0x4:
            *(arg0 + 0x1AA) = *(((s8 *)arg0) + 0x1AA) - 1;
            break;

        case 0x2:
            *(arg0 + 0x1AB) = *(((s8 *)arg0) + 0x1AB) - 1;
            break;

        case 0x8:
            *(arg0 + 0x1AC) = *(((s8 *)arg0) + 0x1AC) - 1;
            break;

        case 0x100:
            *(arg0 + 0x1AD) = *(((s8 *)arg0) + 0x1AD) - 1;
            break;
        }

        temp_a2_2 = *((u8 **)(var_v1 + 0x2C));
        new_var = (s8 *)arg0;
        if (temp_a2_2 != 0) {
            *((u8 **)(temp_a2_2 + 0x28)) = *((u8 **)(var_v1 + 0x28));
        }
        temp_a2_3 = *((u8 **)((new_var2 = (s8 *)var_v1) + 0x28));
        if (temp_a2_3 != 0) {
            *((u8 **)(temp_a2_3 + 0x2C)) = *((u8 **)(new_var2 + 0x2C));
        } else {
            *((u8 **)(new_var + 0x1A0)) = *((u8 **)(new_var2 + 0x2C));
        }
        *(new_var + 0x1A8) = *(new_var + 0x1A8) - 1;
        ((u8 **)(arg0 + 0x180))[*(new_var + 0x1A8)] = var_v1;
    } else {
        var_v1 = *((u8 **)(var_v1 + 0x2C));
        if (var_v1 != 0) {
            goto loop_2;
        }
    }
}
