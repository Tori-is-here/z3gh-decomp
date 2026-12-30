#include "m2c_prelude.h"

s32 gate_character_animation_event_action(void *, s32 selector);
extern u8 *g_render_data_base;

s32 func_001C87B0(s32 arg0, s32 selector)
{
    return gate_character_animation_event_action(g_render_data_base + arg0 * 0x2030 + 0x830, selector);
}
