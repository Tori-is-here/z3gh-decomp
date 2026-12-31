#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector;
typedef struct NodeState {
    u8 unknown_00[0x50];
    Vector color;
} NodeState;
typedef struct Node {
    u8 unknown_00[0x30];
    NodeState *state;
} Node;
typedef struct Scene {
    u8 unknown_000[0x14];
    void *resource;
    u8 unknown_018[0x29C];
    Node *background;
    Node *progress;
    u8 unknown_2BC[0x18C];
    s16 position;
} Scene;
extern Scene *g_mode_reset_word_00428500;
extern void *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(Vector *);
extern void set_resource_translation_context(void *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);

static inline void use_resource(void *resource)
{
    D_004282F8 = resource;
    D_004282FC = 0;
    D_00428300 = 0;
    set_resource_translation_context(resource, 0);
}

static inline void render_node(Node *node, Vector *position, Vector *color)
{
    Scene *scene = g_mode_reset_word_00428500;

    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    use_resource(scene->resource);
    g_mode_render_context_reset_word_00427EB8 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    if (color != 0)
        vu_copy(&node->state->color, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

void func_002DE7F0(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    Vector position;

    render_node(scene->background, 0, 0);
    vu_clear(&position);
    position.y = 185.0f - 1.77f * (128 - scene->position);
    render_node(scene->progress, &position, 0);
}
