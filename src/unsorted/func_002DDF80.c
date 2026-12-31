#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Node {
    u8 unknown_00[0x30];
    u8 *state;
} Node;

typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *textures;
    u8 unknown_018[0x2A4];
    Node *panel;
    u8 unknown_2C0[8];
    Node *labels[2];
    Node *cursors[2];
    u8 unknown_2D8[0xC8];
    void (*finish)(void);
    u8 unknown_3A4[0x20];
    f32 time;
    u8 unknown_3C8[0x18];
    f32 color[4];
    f32 other_color[4];
} Scene;

typedef struct Settings {
    u8 unknown_00[0x24];
    s32 x;
    s32 y;
} Settings;

extern Scene *g_mode_reset_word_00428500;
extern u8 D_00496098[];
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_node(Node *node, f32 *position, f32 *color)
{
    Scene *scene = g_mode_reset_word_00428500;

    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    use_textures(scene->textures, 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    if (color != 0)
        vu_copy(node->state + 0x50, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

void func_002DDF80(void)
{
    Vector4 color;
    Vector4 other_color;
    f32 position[4];
    Settings *settings = (Settings *)D_00496098;
    Scene *scene = g_mode_reset_word_00428500;

    position[0] = settings->x;
    position[1] = settings->y;
    position[2] = 0.0f;
    position[3] = 1.0f;
    vu_copy(&color, scene->color);
    vu_copy(&other_color, scene->other_color);
    if (scene->time >= 15.0f) {
        color.color.a = 0.0f;
        scene->finish = 0;
    } else {
        color.color.a = 1.0f - scene->time / 15.0f;
    }
    other_color.color.a = color.color.a;
    draw_node(scene->panel, 0, color.v);
    draw_node(scene->labels[0], 0, color.v);
    draw_node(scene->labels[1], 0, color.v);
    draw_node(scene->cursors[0], position, color.v);
    draw_node(scene->cursors[1], position, color.v);
}
