#include "m2c_prelude.h"

M2C_UNK update_character_contact_query_state(u8 *arg0, s32 arg1);

void func_001BE850(u8 *arg0)
{
    f32 var_f1;
    update_character_contact_query_state(arg0, 0);
    if (*(((s8 *)arg0) + 0x1FF9) == 0) {
        *((f32 *)(arg0 + 0x44)) = *((f32 *)(arg0 + 0x1848));
    }
    if (*((s16 *)(arg0 + 0xCB4)) != 0) {
        *((f32 *)(arg0 + 0x17BC)) = 0.0f;
    } else {
        var_f1 = 0.1f * *((f32 *)(arg0 + 0xCB8));
        *((f32 *)(arg0 + 0x17BC)) = (1.0f < var_f1) ? (1.0f) : (var_f1);
    }
}
