#include "m2c_prelude.h"

M2C_UNK func_0012FD00();
M2C_UNK prepare_character_render_contexts();
M2C_UNK set_render_feature_bit_0();
extern u8 *g_render_data_base;

void update_character_render_scene(void)
{
    s8 *new_var;
    u8 *var_s0;
    s32 var_s2;
    u8 *temp_s1;
    temp_s1 = g_render_data_base;
    var_s0 = temp_s1 + 0x830;
    if (*((s8 *)(((s8 *)temp_s1) + 0x89b5)) == 1) {
        return;
    }
    new_var = (s8 *)temp_s1;
    set_render_feature_bit_0(*((s32 *)(new_var + 0x892C)));
    var_s2 = 0;
    if (0 < *((s32 *)(new_var + 0x8918))) {
        do {
            prepare_character_render_contexts(var_s0);
            var_s2 += 1;
            var_s0 += 0x2030;
        } while (var_s2 < *((s32 *)(new_var + 0x8918)));
    }
    func_0012FD00();
}
