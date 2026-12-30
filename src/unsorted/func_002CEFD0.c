#include "m2c_prelude.h"

extern u8 *g_shared_state_mask_context;
extern s32 g_active_atr_effect_slots[];
void func_002CEFD0(u8 *object)
{
    s16 *counter = (s16 *)(g_shared_state_mask_context + 0x4D84);
    if (*counter > 0) {
        *counter -= 1;
        if (*(s16 *)(g_shared_state_mask_context + 0x4D84) == 0)
            *(s16 *)(g_shared_state_mask_context + 0x4D86) &= 0x7FFF;
    }
    g_active_atr_effect_slots[*(s16 *)(object + 0x3E)] = 0;
}
