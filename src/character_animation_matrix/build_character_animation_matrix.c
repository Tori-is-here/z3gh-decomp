#include "m2c_prelude.h"
#include "vu_inline.h"

M2C_UNK rotate_loaded_vu_matrix_pair_about_y();
M2C_UNK save_vu_matrix_and_load_optional();
extern M2C_UNK g_mode_vu_render_state_context_003A7000[];

void build_character_animation_matrix(u8 *arg0, u8 *arg1)
{
    if (arg1 == 0) {
        arg1 = arg0;
    }
    save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
    vu_translate(arg0 + 0x40);
    rotate_loaded_vu_matrix_pair_about_y(*((s32 *)(arg0 + 0x17A4)));
    vu_store_transform(arg1);
    vu_restore_transform();
}
