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
    s16 unknown_000[4];
    s16 side;
    u8 unknown_00A[0x56];
    Node *nodes[6];
    u8 unknown_078[0x1CC];
    u8 *textures;
} Scene;

typedef struct RenderState {
    u8 unknown_00[0x10];
    f32 color[4];
    u8 unknown_20[0x30];
} RenderState;

extern void load_default_render_state_record(RenderState *);
extern void update_render_state_record(RenderState *);
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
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

void func_002F8710(Scene *scene)
{
    Node *nodes[6] = {0};
    Node *node;
    s32 i;

    nodes[0] = scene->nodes[0];
    nodes[1] = scene->nodes[1];
    nodes[2] = scene->nodes[2];
    nodes[3] = scene->nodes[3];
    nodes[4] = scene->nodes[4];
    nodes[5] = scene->nodes[5];
    use_textures(scene->textures, 0x4000);
    for (i = 0; i < 6; i++) {
        node = nodes[i];

        if (node != 0) {
            RenderState state;
            f32 shade;

            load_default_render_state_record(&state);
            push_render_state_record(0);
            shade = 1.0f;
            if (node == scene->nodes[2] || node == scene->nodes[4]) {
                if (scene->side != 0)
                    shade = 0.5f;
            } else if (node == scene->nodes[3] || node == scene->nodes[5]) {
                if (scene->side == 0)
                    shade = 0.5f;
            }
            state.color[2] = shade;
            state.color[1] = shade;
            state.color[0] = shade;
            update_render_state_record(&state);
            advance_render_animation_node(node, 1.0f);
            collect_render_queue_records(node);
            pop_render_state_record();
        }
    }
}
