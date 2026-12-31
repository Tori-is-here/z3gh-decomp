#include "m2c_prelude.h"

typedef struct Render {
    u8 unknown_0000[0x892C];
    s32 is_hidden;
    f32 speed;
    u8 unknown_8934[0x28];
    f32 time;
    u8 unknown_8960[0x24];
    s16 mode;
    u8 unknown_8986[0x16C];
    s8 is_paused;
} Render;

extern Render *g_render_data_base;
extern f32 D_004D27E4[];
extern void dispatch_record_word_18_unless_both_0x2800_flags_set(void);
extern void func_002D7CD0(void);

static inline s32 is_stopped(void)
{
    return g_render_data_base->is_paused != 0 && g_render_data_base->time > 0.0f;
}

/* Draws the background, unless it is hidden or the scene is stopped. */
void background_main_callback(void)
{
    if (g_render_data_base->is_hidden)
        return;
    if (!is_stopped() || g_render_data_base->mode != 0) {
        D_004D27E4[0] = g_render_data_base->speed;
        dispatch_record_word_18_unless_both_0x2800_flags_set();
        func_002D7CD0();
    }
}
