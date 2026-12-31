#include "m2c_prelude.h"
typedef struct Archive { u8 unknown_00[0x1C]; void **records; } Archive;
typedef struct Mode {
    u8 unknown_00[0x14];
    Archive *archive;
    u8 *textures;
} Mode;
typedef struct Panel {
    s32 unknown_00;
    f32 time;
    f32 alpha;
    void *node;
    void *cursors[2];
} Panel;
extern Mode *g_mode_reset_word_004284D4;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_004280AC, D_004280B0;
extern void set_resource_translation_context(u8 *, s32);
extern void func_00134600(f32 *, s32);
extern void func_00137930(s32, f32 *, s32, u64, u64);
extern void append_two_projected_render_records(void *, void *);
extern void flush_render_packet_batch(void);
extern void advance_render_animation_node(void *, f32);
extern void collect_and_render_records_for_node(void *);
extern void *acquire_render_record_node(void *, f32);
typedef struct Vector { f32 x, y, z, w; } Vector;
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
static inline void draw_quad(f32 *color)
{
    Vector start = {0.0f, 0.0f, 100.0f, 1.0f};
    Vector end = {D_004280AC, D_004280B0, 100.0f, 1.0f};

    func_00134600(0, 0);
    func_00137930(0x900, color, -1, 0x44, 0);
    append_two_projected_render_records(&start, &end);
    flush_render_packet_batch();
}
static inline void draw_shade(Panel *panel)
{
    f32 color[4] = {0};

    color[3] = panel->alpha;
    draw_quad(color);
}
static inline void draw_node(void *node)
{
    advance_render_animation_node(node, 1.0f);
    collect_and_render_records_for_node(node);
}
void func_002BD060(Panel *panel)
{
    Mode *mode = g_mode_reset_word_004284D4;
    void *node = panel->node;
    s32 i;

    draw_shade(panel);
    use_textures(mode->textures, 0xFF00);
    if (node)
        draw_node(node);
    if (panel->time > 0.0f) {
        if (panel->cursors[0]) {
            for (i = 0; i < 2; i++)
                draw_node(panel->cursors[i]);
        } else {
            panel->cursors[0] = acquire_render_record_node(mode->archive->records[3], 0.0f);
            panel->cursors[1] = acquire_render_record_node(mode->archive->records[5], 0.0f);
        }
    }
}
