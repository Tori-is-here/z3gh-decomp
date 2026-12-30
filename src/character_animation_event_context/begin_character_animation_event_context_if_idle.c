#include "m2c_prelude.h"

extern void *g_render_data_base;

void begin_character_animation_event_context_if_idle(void *arg0, s32 arg1)
{
    s8 *new_var;
    s32 new_var2;
    new_var = (s8 *)g_render_data_base;
    if (*((s8 *)(((s8 *)g_render_data_base) + (0x8AF2 & 0xFFFFu))) > 0) {
        return;
    }
    *((s8 *)(new_var + 0x8AED)) = 1;
    *((s8 *)(new_var + 0x8AF2)) = 1;
    *((s8 *)(new_var + 0x8AF3)) =
        (s8)(new_var2 = *((s32 *)(((s8 *)(*((void **)(((s8 *)arg0) + 0x1354)))) + 0x1350)));
    *((s32 *)(new_var + 0x895C)) = 0;
    *((s32 *)(((s8 *)(*((void **)(((s8 *)arg0) + 0x1354)))) + 0xC9C)) = 0;
    *((s32 *)(new_var + 0x8968)) = arg1;
}
