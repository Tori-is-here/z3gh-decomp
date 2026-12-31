#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

typedef struct Node {
    u8 unknown_00[0x30];
    f32 *state;
} Node;

typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *textures;
    Node *unknown_018;
    u8 unknown_01C[0x24];
    Node *cursor;
    u8 unknown_044[0x230];
    Node *panel;
    u8 unknown_278[0xF8];
    void (*update)();
    u8 unknown_374[4];
    s32 unknown_378;
    u8 unknown_37C[0x40];
    f32 time;
} Scene;

extern f32 D_0042803C;
extern void apply_render_position_vector(f32 *);
extern void set_render_record_value(Node *, s32, f32);
extern Scene *g_mode_reset_word_00428500;
extern u8 *D_00428504;
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void func_002E5830(), func_002E5D10(), func_002E45C0(), func_002E5820();

static inline void draw_node(Node *node, f32 *position)
{
    Scene *scene = g_mode_reset_word_00428500;

    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    use_textures(scene->textures, 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    collect_render_queue_records(node);
    pop_render_state_record();
}

static inline void place_speech(void)
{
    Scene *scene = g_mode_reset_word_00428500;

    if (scene->update != func_002E5830 && scene->update != func_002E5D10 && scene->update != func_002E45C0 &&
        scene->update != func_002E5820) {
        vu_copy(D_00428504 + 0x40, scene->cursor->state + 8);
    } else if (scene->update == func_002E5820 && scene->time >= 60.0f) {
        vu_copy(D_00428504 + 0x40, scene->cursor->state + 8);
    } else {
        vu_copy(D_00428504 + 0x40, scene->panel->state + 8);
        scene->cursor->state[9] += 20.0f;
    }
}

void func_002E27B0(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    f32 position[4];

    vu_clear(position);
    position[1] = 167.0f * scene->time / 25.0f;
    position[0] = -52.0f * scene->time / 25.0f;
    draw_node(scene->cursor, position);
    set_render_record_value(scene->unknown_018, 1, 35.0f);
    scene->time += D_0042803C;
    if (scene->time >= 25.0f) {
        scene->time = 0.0f;
        scene->unknown_378 = 0;
        set_render_record_value(scene->unknown_018, 1, 300.0f);
        set_render_record_value(scene->panel, 1, 0.0f);
    }
    place_speech();
}
