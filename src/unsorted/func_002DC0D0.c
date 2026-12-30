#include "m2c_prelude.h"

extern u8 *g_mode_reset_word_00428500;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
static inline void draw_node(void *node)
{
    u8 *scene = g_mode_reset_word_00428500;

    push_render_state_record(0);
    push_render_state_record(0);
    use_textures(*(u8 **)(scene + 0x14), 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    collect_render_queue_records(node);
    pop_render_state_record();
}
void func_002DC0D0(void)
{
    u8 *scene = g_mode_reset_word_00428500;

    draw_node(*(void **)(scene + 0x340));
    draw_node(*(void **)(scene + 0x344));
}
