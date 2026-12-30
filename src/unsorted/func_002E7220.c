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
extern u8 D_00496098[];
extern u8 *g_mode_reset_word_00428500;
extern void func_002E5830(), func_002E5D10(), func_002E45C0();
extern void set_render_runtime_word_00231E00(s32);
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(f32 *);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void flush_render_queue_records(void);
typedef struct Node { u8 unknown_00[0x30]; f32 *state; } Node;
typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *textures;
    u8 unknown_018[0x28];
    Node *cursor;
    Node *label;
    u8 unknown_048[0x22C];
    Node *panel;
    u8 unknown_278[0xF8];
    void (*update)();
} Scene;
void func_002E7220(void)
{
    f32 position[4];
    Scene *scene = (Scene *)g_mode_reset_word_00428500;
    s16 *setup = (s16 *)D_00496098;

    if (scene->update != func_002E5830 && scene->update != func_002E5D10 && scene->update != func_002E45C0)
        vu_copy(position, scene->cursor->state + 8);
    else
        vu_copy(position, scene->panel->state + 8);
    position[2] = 0.0f;
    set_render_runtime_word_00231E00(setup[14]);
    push_render_state_record(0);
    apply_render_position_vector(position);
    use_textures(scene->textures, 0);
    advance_render_animation_node(scene->label, 1.0f);
    scene->label->state[10] = 100.0f;
    collect_render_queue_records(scene->label);
    pop_render_state_record();
    flush_render_queue_records();
}
