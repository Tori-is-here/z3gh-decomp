#include "m2c_prelude.h"

typedef struct Source { u8 unknown_00[0x14]; void **nodes; u32 unknown_18; void **records; } Source;
typedef struct Screen {
    Source *source;
    u8 *textures;
    s32 unknown_08;
    void *background;
    void *title;
    void *cursor;
    void *panel;
    u8 unknown_1C[0x14];
    void *footer;
    s32 unknown_34;
    void *glow;
    f32 glow_step;
} Screen;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void *build_render_node_from_source(void *, f32);
extern void *acquire_render_record_node(void *, f32);
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
void func_002D9470(Screen *screen)
{
    use_textures(screen->textures, 0x1000);
    screen->background = build_render_node_from_source(screen->source->nodes[0], 0.0f);
    screen->title = acquire_render_record_node(screen->source->records[11], 0.0f);
    screen->cursor = acquire_render_record_node(screen->source->records[10], 0.0f);
    screen->panel = build_render_node_from_source(screen->source->nodes[2], 0.0f);
    screen->footer = build_render_node_from_source(screen->source->nodes[4], 0.0f);
    screen->glow = acquire_render_record_node(screen->source->records[43], 0.0f);
    screen->glow_step = 5.0f;
}
