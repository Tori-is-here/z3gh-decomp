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
    void *unknown_2C;
    void *background;
} Nodes;
typedef struct State {
    u8 *owner;
    s32 phase;
    f32 time;
    f32 duration;
    u8 unknown_10[0xC];
    u16 results[2];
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
extern void func_00258E20(State *);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_node_graph(void *, s32);
extern void *build_render_node_from_source(void *, f32);
extern void func_0025C700();
extern void func_0025CAB0();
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
static inline f32 get_result_frame(u16 result)
{
    switch (result) {
    case 1:
        return 1.0f;
    case 2:
        return 2.0f;
    case 4:
        return 4.0f;
    case 8:
        return 3.0f;
    }
    return 0.0f;
}
void func_0025CBA0(u8 *task)
{
    Scene *scene = D_00427A04;
    State *state = (State *)(task + 0x30);
    Nodes *nodes = (Nodes *)(state->owner + 0x30);
    s32 i;
    s32 number;

    if (is_stopped())
        return;
    state->time += D_00428304;
    use_textures(scene->textures, 0x4000000);
    advance_render_animation_node(nodes->background, 1.0f);
    set_render_record_value(nodes->primary, 1, state->time);
    func_00258E20(state);
    for (i = 0; i < 2; i++) {
        s32 side = find_character_animation_scale_key_index(state->characters[i]);
        f32 frame = get_result_frame(state->results[i]);

        if (i == 0)
            number = (side & 1) * 3 + 0x7D;
        else
            number = (side & 1) * 3 + 0x83;
        set_render_record_value(func_0025E760(nodes->primary, number), 0, frame);
    }
    update_render_animation_node(nodes->primary);
    if (!(state->time < 100.0f)) {
        state->phase = 3;
        state->time = 0.0f;
        set_task_callback(task, func_0025CAB0);
        set_task_callback(state->owner, func_0025C700);
        if (nodes->primary != 0)
            collect_render_node_graph(nodes->primary, 1);
        nodes->primary = 0;
        use_textures(scene->textures, 0x4000000);
        number = (find_character_animation_scale_key_index(state->characters[0]) & 1) + 0x61;
        nodes->primary = build_render_node_from_source(scene->assets->sources[number], 0.0f);
    }
}
