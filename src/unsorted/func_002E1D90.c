#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct NodeState {
    u8 unknown_00[0x24];
    f32 y;
    u8 unknown_28[0x28];
    f32 color[4];
    f32 *alpha;
} NodeState;

typedef struct Node {
    u8 unknown_00[0x30];
    NodeState *state;
} Node;

typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *textures;
    u8 unknown_018[8];
    Node *nodes[7];
    Node *marker;
    u8 unknown_040[0x348];
    void (*step)(void);
    u8 unknown_38C[0x18];
    s32 selection;
    u8 unknown_3A8[0x18];
    f32 time;
} Scene;

extern Scene *g_mode_reset_word_00428500;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern void advance_render_animation_node(Node *, f32);
extern void apply_render_position_vector(const f32 *);
extern void collect_render_queue_records(Node *);
extern void func_002E1CC0(void);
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

static inline void set_vector(Vector *vector, f32 x, f32 y, f32 z, f32 w)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    vector->w = w;
}

/* Fades in the marker on the selected line of a menu. */
void func_002E1D90(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    f32 position[4];
    f32 color[4];
    f32 *alpha;

    vu_clear(position);
    set_vector((Vector *)color, 1.0f, 1.0f, 1.0f, 1.0f);
    position[1] = scene->nodes[scene->selection]->state->y - 140.0f;
    alpha = &color[3];
    *alpha = scene->time / 10.0f;
    if (*alpha > 0.3f)
        *alpha = 0.3f;
    draw_node(scene->marker, position, color);
    scene->time += D_0042803C;
    if (scene->time > 10.0f) {
        scene->time = 0.0f;
        scene->step = func_002E1CC0;
    }
}
