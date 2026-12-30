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
typedef struct Scene { u8 unknown_000[0x14]; u8 *textures; u8 unknown_018[0x318]; Node *first; Node *second; Node *others[1]; u8 unknown_33C[0x34]; void (*update)(); u8 unknown_374[0x6C]; f32 low[4]; f32 high[4]; } Scene;
extern Scene *g_mode_reset_word_00428500;
extern s8 D_0042850C;
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void func_002DC620();
static inline void draw_node_at(Node *node, f32 *position)
{
    Scene *scene = g_mode_reset_word_00428500;

    push_render_state_record(0);
    push_render_state_record(0);
    use_textures(scene->textures, 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    if (position)
        vu_copy(node->state + 20, position);
    collect_render_queue_records(node);
    pop_render_state_record();
}
void func_002DC1B0(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    f32 *position;

    if (scene->update == func_002DC620)
        position = scene->low;
    else
        position = scene->high;
    draw_node_at(scene->first, position);
    draw_node_at(scene->second, position);
    draw_node_at(scene->others[D_0042850C], position);
}
