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
    u8 unknown_018[0x280];
    Node *marker;
    u8 unknown_29C[0xF0];
    void (*draw_marker)(void);
    u8 unknown_390[0x18];
    s32 selection;
    u8 unknown_3AC[0x18];
    f32 marker_time;
} Scene;
extern Scene *g_mode_reset_word_00428500;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern void func_002DD640(void);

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

void func_002DD700(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    f32 position[4];
    f32 color[4];

    color[0] = 1.0f;
    color[1] = 1.0f;
    color[2] = 1.0f;
    color[3] = scene->marker_time / 10.0f;
    vu_clear(position);
    position[1] = 40.0f * scene->selection;
    draw_node(scene->marker, position, color);
    scene->marker_time += D_0042803C;
    if (!(scene->marker_time < 10.0f)) {
        scene->marker_time = 0.0f;
        scene->draw_marker = func_002DD640;
    }
}
