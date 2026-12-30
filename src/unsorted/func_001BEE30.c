#include "m2c_prelude.h"

M2C_UNK update_character_contact_query_state();

void func_001BEE30(u8 *arg0)
{
    update_character_contact_query_state(arg0, 0);
    if (M2C_FIELD(arg0, s8 *, 0x1FF9) == 0) {
        M2C_FIELD(arg0, f32 *, 0x44) = (f32)M2C_FIELD(arg0, f32 *, 0x1848);
    }
    if (M2C_FIELD(arg0, s16 *, 0xCB4) == 0 && M2C_FIELD(arg0, f32 *, 0xCB8) < 4.0f) {
        M2C_FIELD(arg0, s32 *, 0x17BC) = 0x3E4CCCCD;
    } else {
        M2C_FIELD(arg0, s32 *, 0x17BC) = 0;
    }
}
