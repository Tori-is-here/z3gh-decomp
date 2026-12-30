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
typedef struct Node { u8 unknown_00[0x30]; f32 *state; } Node;
typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *textures;
    u8 unknown_018[0x28];
    Node *cursor;
    u8 unknown_044[0x230];
    Node *panel;
    u8 unknown_278[0xF8];
    void (*update)();
    u8 unknown_374[0x48];
    f32 time;
} Scene;
extern Scene *g_mode_reset_word_00428500;
extern u8 *D_00428504;
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void func_002E5830(), func_002E5D10(), func_002E45C0(), func_002E5820();
static inline void draw_node(Node *node)
{
    Scene *scene = g_mode_reset_word_00428500;

    push_render_state_record(0);
    push_render_state_record(0);
    use_textures(scene->textures, 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    collect_render_queue_records(node);
    pop_render_state_record();
}
static inline void place_speech(void)
{
    Scene *scene = g_mode_reset_word_00428500;

    if (scene->update != func_002E5830 && scene->update != func_002E5D10 && scene->update != func_002E45C0 && scene->update != func_002E5820) {
        vu_copy(D_00428504 + 0x40, scene->cursor->state + 8);
    } else if (scene->update == func_002E5820 && scene->time >= 60.0f) {
        vu_copy(D_00428504 + 0x40, scene->cursor->state + 8);
    } else {
        vu_copy(D_00428504 + 0x40, scene->panel->state + 8);
        scene->cursor->state[9] += 20.0f;
    }
}
void func_002E29D0(void)
{
    draw_node(((Scene *)g_mode_reset_word_00428500)->cursor);
    place_speech();
}
