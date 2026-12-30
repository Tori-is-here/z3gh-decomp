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
    u8 unknown_018[0x64];
    Node *node;
    u8 unknown_080[0x2F0];
    void (*update)(void);
    u8 unknown_374[0x30];
    s32 mode;
    u8 unknown_3A8[0x28];
    f32 elapsed;
    u8 unknown_3D4[0xC];
    f32 active_color[4];
    f32 idle_color[4];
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
extern void func_002E6D60(void);
extern void func_002E7FA0(void);
extern void func_002E6B20(void);
extern void func_002E5D10(void);
extern void func_002E5820(void);
extern void func_002E71D0(void);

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

static inline void draw_node(Scene *scene, Node *node, const f32 *position, f32 *color)
{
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

void func_002E1890(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    f32 color[4];

    if (scene->mode == 6)
        return;
    if (scene->update == 0)
        return;
    if (scene->update == func_002E6D60 || scene->update == func_002E7FA0) {
        vu_copy(color, scene->idle_color);
        color[3] = 1.0f;
        draw_node(g_mode_reset_word_00428500, scene->node, 0, color);
    } else if (scene->update == func_002E6B20 || scene->update == func_002E5D10) {
        vu_copy(color, scene->idle_color);
        color[3] = 1.0f - scene->elapsed / 25.0f;
        if (color[3] <= 0.0f)
            return;
        draw_node(g_mode_reset_word_00428500, scene->node, 0, color);
    } else if (scene->update == func_002E5820) {
        vu_copy(color, scene->idle_color);
        color[3] = (scene->elapsed - 60.0f) / 25.0f;
        if (!(color[3] < 1.0f))
            color[3] = 1.0f;
        if (color[3] < 0.0f)
            return;
        draw_node(g_mode_reset_word_00428500, scene->node, 0, color);
    } else if (scene->update == func_002E71D0) {
        vu_copy(color, scene->idle_color);
        color[3] = (scene->elapsed - 25.0f) / 10.0f;
        if (!(color[3] < 1.0f))
            color[3] = 1.0f;
        if (color[3] < 0.0f)
            return;
        draw_node(g_mode_reset_word_00428500, scene->node, 0, color);
    } else {
        draw_node(scene, scene->node, 0, scene->active_color);
    }
}
