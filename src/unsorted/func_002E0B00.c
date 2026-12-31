#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct NodeState {
    u8 unknown_00[0x50];
    f32 color[4];
} NodeState;

typedef struct Node {
    u8 unknown_00[0x30];
    NodeState *state;
} Node;

typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *textures;
    u8 unknown_018[0x8C];
    Node *previous;
    Node *next;
    u8 unknown_0AC[0x2FC];
    s32 unknown_3A8;
    u8 unknown_3AC[0x54];
    s16 *values[3];
    s32 limits[3];
} Scene;

extern Scene *g_mode_reset_word_00428500;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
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

static inline void set_node_color(Node *node, f32 *color)
{
    if (color != 0)
        vu_copy(node->state->color, color);
}

static inline void draw_node(Node *node, const f32 *position, f32 *color)
{
    Scene *scene = g_mode_reset_word_00428500;

    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    use_textures(scene->textures, 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    set_node_color(node, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

void func_002E0B00(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    f32 offsets[3] = {0.0f, 62.0f, 24.0f};
    f32 position[4];
    s32 row = scene->unknown_3A8;

    if (row != 3) {
        vu_clear(position);
        position[1] = 40.0f * row;
        if (*scene->values[row] != scene->limits[row] - 1)
            draw_node(scene->next, position, 0);
        position[0] = offsets[row];
        if (*scene->values[row] != 0)
            draw_node(scene->previous, position, 0);
    }
}
