#include "m2c_prelude.h"

M2C_UNK update_character_contact_query_state();

void func_001B78D0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x17BC) = 0;
    update_character_contact_query_state(arg0, 0);
    if (M2C_FIELD(arg0, s8 *, 0x1FF9) == 0) {
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) M2C_FIELD(arg0, f32 *, 0x1848);
    }
}
