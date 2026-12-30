#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Nodes {
    void *unknown_00;
    void *primary;
    void *title;
    void *names[2];
    u8 unknown_14[8];
    void *pictures[2];
    void *effects[2];
} Nodes;
typedef struct State {
    u8 *owner;
    s32 phase;
    s32 unknown_08;
    f32 time;
    f32 limit;
    u8 unknown_14[0x20];
    s16 characters[2];
} State;
typedef struct Found { u8 unknown_00[0x30]; u8 *data; } Found;
typedef struct Assets { u8 unknown_00[0x14]; void **sources; } Assets;
typedef struct Scene { u8 unknown_0000[0x10EC]; u8 *textures; u8 unknown_10F0[4]; Assets *assets; } Scene;
extern Scene *D_00427A04;
extern u8 *g_render_data_base;
extern f32 D_00428304;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void set_render_record_value(void *, s32, f32);
extern void update_render_animation_node(void *);
extern s32 find_character_animation_scale_key_index(s32);
extern Found *func_0025E760(void *, s32);
extern void func_00258F00(u8 *, s32);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_node_graph(void *, s32);
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void *build_render_node_from_source(void *, f32);
extern void func_0025BF40();
extern void func_0025B8D0();
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
static inline s32 is_stopped(void)
{
    if (g_render_data_base != 0)
        return *(s32 *)(g_render_data_base + 0x892C);
    return 0;
}
void func_0025C3A0(u8 *task)
{
    Scene *scene = D_00427A04;
    State *state = (State *)(task + 0x30);
    Nodes *nodes = (Nodes *)(state->owner + 0x30);
    f32 left;
    s32 i;
    if (is_stopped())
        return;
    state->time += D_00428304;
    use_textures(scene->textures, 0x4000000);
    left = state->limit - state->time;
    if (left <= 40.0f) {
        set_render_record_value(nodes->primary, 1, left);
        update_render_animation_node(nodes->primary);
        for (i = 0; i < 2; i++) {
            Found *found;
            if (find_character_animation_scale_key_index(state->characters[i]) & 1)
                found = func_0025E760(nodes->primary, 15);
            else
                found = func_0025E760(nodes->primary, 14);
            if (found != 0)
                func_00258F00(found->data, state->characters[i]);
        }
        for (i = 0; i < 2; i++) {
            advance_render_animation_node(nodes->names[i], 1.0f);
            advance_render_animation_node(nodes->effects[i], 1.0f);
        }
    }
    if (!(state->time < state->limit)) {
    state->phase = 1;
    state->time = 0.0f;
    set_task_callback(task, func_0025BF40);
    set_task_callback(state->owner, func_0025B8D0);
    use_textures(scene->textures, 0x4000000);
    if (nodes->primary != 0)
        collect_render_node_graph(nodes->primary, 1);
    nodes->primary = 0;
    push_render_state_record(0);
    nodes->primary = build_render_node_from_source(scene->assets->sources[110], 0.0f);
    pop_render_state_record();
    for (i = 0; i < 2; i++) {
        Found *found;
        if (find_character_animation_scale_key_index(state->characters[i]) & 1)
            found = func_0025E760(nodes->primary, 15);
        else
            found = func_0025E760(nodes->primary, 14);
        if (found != 0)
            func_00258F00(found->data, state->characters[i]);
    }
    for (i = 0; i < 2; i++) {
        s32 kind = find_character_animation_scale_key_index(state->characters[i]) & 1;
        s32 number = kind ? 23 : 22;
        if (nodes->names[i] != 0)
            collect_render_node_graph(nodes->names[i], 1);
        nodes->names[i] = 0;
        push_render_state_record(0);
        nodes->names[i] = build_render_node_from_source(scene->assets->sources[number], 0.0f);
        pop_render_state_record();
        nodes->pictures[i] = build_render_node_from_source(scene->assets->sources[114 + kind], 0.0f);
    }
    nodes->title = build_render_node_from_source(scene->assets->sources[123], 0.0f);
    for (i = 0; i < 2; i++) {
        if (nodes->effects[i] != 0)
            collect_render_node_graph(nodes->effects[i], 1);
        nodes->effects[i] = 0;
    }
    }
}
