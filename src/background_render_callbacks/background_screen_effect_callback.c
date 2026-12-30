#include "m2c_prelude.h"

M2C_UNK background_noop_hook_001F9200();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
extern u8 *g_render_data_base;
extern s32 D_004D27EC[];

void background_screen_effect_callback(void)
{
    if (1 == M2C_FIELD(g_render_data_base, s8 *, 0x89b5)) {
        return;
    }
    if (!(*D_004D27EC & 1)) {
    } else {
        push_vu_register_state(0);
        background_noop_hook_001F9200();
        pop_vu_register_states(1);
    }
}
