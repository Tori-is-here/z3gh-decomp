#include "m2c_prelude.h"
#include "vu_inline.h"
#include "vector4.h"

typedef struct Sprite {
    u8 unknown_00[0x50];
    Vector4 color;
} Sprite;

typedef struct Node {
    u8 unknown_00[0x30];
    Sprite *sprite;
} Node;

typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *textures;
    u8 unknown_018[0x2DC];
    Node *title;
    Node *left;
    Node *right;
    Node *footer;
    Node *left_label;
    Node *right_label;
    Node *left_value;
    Node *right_value;
    Node *selected_value;
    Node *title_label;
    u8 unknown_31C[0x118];
    s32 left_amount;
    s32 right_amount;
} Scene;

extern Scene *g_mode_reset_word_00428500;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void advance_render_animation_node(Node *, f32);
extern void apply_render_position_vector(void *);
extern void collect_render_queue_records(Node *);
extern void pop_render_state_record(void);
extern void push_render_state_record(void *);
extern void set_resource_translation_context(u8 *, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_node(Node *node, void *position, Vector4 *color)
{
    Scene *scene = g_mode_reset_word_00428500;

    push_render_state_record(0);
    push_render_state_record(0);
    if (position)
        apply_render_position_vector(position);
    use_textures(scene->textures, 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    if (color)
        vu_copy(&node->sprite->color, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

/* Draws two sliders under a title, each with its bar, label and value; a selected slider is white. */
void func_002DCC50(Vector4 *title_color, Vector4 *left_color, Vector4 *right_color, Vector4 *footer_color)
{
    Scene *scene = g_mode_reset_word_00428500;
    Vector4 position;

    draw_node(scene->title, 0, title_color);
    draw_node(scene->title_label, 0, title_color);
    position.v[0] = 0.0f;
    position.v[1] = -44.0f;
    position.v[2] = 0.0f;
    position.v[3] = 1.0f;
    draw_node(scene->left, 0, left_color);
    draw_node(scene->left_label, &position, left_color);
    position.v[0] = -75.0f + 0.43f * scene->left_amount;
    if (left_color->v[0] != 1.0f) {
        draw_node(scene->left_value, &position, left_color);
    } else {
        position.v[1] = 0.0f;
        draw_node(scene->selected_value, &position, left_color);
    }
    position.v[0] = 0.0f;
    position.v[1] = 44.0f;
    position.v[2] = 0.0f;
    position.v[3] = 1.0f;
    draw_node(scene->right, 0, right_color);
    draw_node(scene->right_label, 0, right_color);
    position.v[0] = -75.0f + 0.43f * scene->right_amount;
    if (right_color->v[0] != 1.0f) {
        position.v[1] = 0.0f;
        draw_node(scene->right_value, &position, right_color);
    } else {
        draw_node(scene->selected_value, &position, right_color);
    }
    draw_node(scene->footer, 0, footer_color);
}
