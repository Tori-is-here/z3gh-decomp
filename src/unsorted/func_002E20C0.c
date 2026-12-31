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

typedef struct Entry {
    u8 unknown_00[0x24];
    f32 angle;
} Entry;

typedef struct NodeB {
    u8 unknown_00[0x30];
    Entry *state;
} NodeB;

typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *textures;
    u8 unknown_018[8];
    NodeB *nodes[7];
    Node *marker;
    u8 unknown_040[0x330];
    void *callback;
    u8 unknown_374[0x14];
    void (*step)(void);
    u8 unknown_38C[0x18];
    s32 selection;
    u8 unknown_3A8[0x18];
    f32 time;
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

extern void func_002DC530(void), func_002DC370(void);

void func_002E20C0(const f32 *position, f32 alpha)
{
    Scene *scene = g_mode_reset_word_00428500;
    f32 color[4];
    s32 i;

    for (i = 0; i < 7; i++) {
        if (i != scene->selection) {
            color[0] = 0.5f;
            color[1] = 0.5f;
            color[2] = 0.5f;
            color[3] = 1.0f;
        } else if (i == 5 && (scene->callback == func_002DC530 || scene->callback == func_002DC370)) {
            color[0] = 0.5f;
            color[1] = 0.5f;
            color[2] = 0.5f;
            color[3] = 1.0f;
        } else {
            color[0] = 1.0f;
            color[1] = 1.0f;
            color[2] = 1.0f;
            color[3] = 1.0f;
        }
        color[3] = alpha;
        draw_node((Node *)scene->nodes[i], position, color);
    }
}
