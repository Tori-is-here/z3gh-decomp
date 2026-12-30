#include "m2c_prelude.h"

s32 refresh_character_animation_resource_binding();
M2C_UNK release_character_render_context_and_components();
extern void *g_render_data_base;

void refresh_character_animation_binding_if_ready(s32 arg0) {
    if ((refresh_character_animation_resource_binding(arg0 + 0x650) != 0) && (M2C_FIELD(g_render_data_base, s16 *, 0x8984) == 0)) {
        release_character_render_context_and_components(arg0, -1);
    }
}
