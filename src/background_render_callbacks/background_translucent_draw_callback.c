#include "m2c_prelude.h"

M2C_UNK dispatch_record_word_14_when_0x0800_flag_set();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
extern u8 *g_render_data_base;
extern s32 D_004D27EC[];

void background_translucent_draw_callback(void)
{
    if (M2C_FIELD(g_render_data_base, s8 *, 0x89b5) == 1) {
        return;
    } else {
        if (!(1 & *D_004D27EC)) {
        } else {
            push_vu_register_state(0);
            dispatch_record_word_14_when_0x0800_flag_set();
            pop_vu_register_states(1);
        }
    }
}
