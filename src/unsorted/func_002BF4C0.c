#include "m2c_prelude.h"

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
typedef struct Source { u8 unknown_00[0x14]; void **nodes; s32 unknown_18; void **records; } Source;
typedef struct Screen { u8 unknown_00[0xC]; Source *source; u8 *textures; } Screen;
typedef struct Work { u8 unknown_00[0x10]; void *icons[14]; void *frame; void *cursor; u8 unknown_50[0x23]; u8 count; } Work;
extern Screen *g_mode_reset_word_004284D8;
extern void collect_render_node_graph();
extern void *build_render_node_from_source(void *, f32);
extern void *acquire_render_record_node(void *, f32);
void func_002BF4C0(Work *work)
{
    Screen *screen = g_mode_reset_word_004284D8;
    s32 i;

    use_textures(screen->textures, 0x1000);
    for (i = 0; i < work->count; i++) {
        if (work->icons[i])
            collect_render_node_graph(work->icons[i], 1);
        work->icons[i] = acquire_render_record_node(screen->source->records[i + 25], 0.0f);
    }
    if (work->frame)
        collect_render_node_graph(work->frame, 1);
    work->frame = build_render_node_from_source(screen->source->nodes[2], 0.0f);
    if (work->cursor)
        collect_render_node_graph(work->cursor, 1);
    work->cursor = build_render_node_from_source(screen->source->nodes[8], 0.0f);
}
