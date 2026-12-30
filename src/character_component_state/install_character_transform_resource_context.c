#include "m2c_prelude.h"

M2C_UNK build_resource_transform_matrix_hierarchy();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
extern M2C_UNK g_mode_vu_render_state_context_003A7000[];
extern s32 D_00427F70;
extern s32 D_00427F80;

void install_character_transform_resource_context(u8 *arg0) {
    D_00427F70 = (int) (arg0 + 8);
    D_00427F80 = M2C_FIELD(arg0, s32 *, 0x408);
    push_vu_register_state(&(*g_mode_vu_render_state_context_003A7000));
    build_resource_transform_matrix_hierarchy(M2C_FIELD(M2C_FIELD(arg0, u8 **, 4), s32 *, 0x14));
    pop_vu_register_states(1);
}
