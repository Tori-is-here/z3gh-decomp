#include "m2c_prelude.h"
typedef struct RenderRecordNode { s32 unknown_00[4]; f32 speed; } RenderRecordNode;
extern RenderRecordNode *acquire_render_record_node(void *timeline, f32 value);
extern RenderRecordNode *build_render_node_from_source(void *source, f32 value);
extern void collect_render_node_graph(RenderRecordNode *node, s32 mode);
extern void set_resource_translation_context(u8 *, s32);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_002BE990(void *, s32, s32);
extern void func_002862C0(void *);
extern void func_00287D70(void *);
extern void func_002EC8D0(void *);
typedef struct Sources { void *entries[32]; } Sources;
typedef struct Timelines { void *entries[400]; } Timelines;
typedef struct Model { u8 unknown_00[0x14]; Sources *sources; void *unknown_18; Timelines *timelines; } Model;
typedef struct Assets { u8 unknown_00[8]; Model *model; u8 *textures; } Assets;
typedef struct Work {
    s8 state, portrait, unknown_02[2], first, second, unknown_06; u8 flipped; u8 unknown_08[2]; u8 kind, step;
    u8 unknown_0C[0x20]; void *effect, *voice, *window; RenderRecordNode *left, *right, *top; RenderRecordNode *arrow, *bottom, *picture; f32 time;
} Work;
typedef struct Work2 {
    s8 state, portrait, unknown_02[2], first, second, unknown_06; u8 flipped; u8 unknown_08[2]; u8 kind, step;
    u8 unknown_0C[0x20]; void *effect, *voice, *window; RenderRecordNode *nodes[7]; f32 time;
} State;
typedef struct Task { u8 unknown_00[0x1C]; void (*callback)(struct Task *); u8 unknown_20[0x10]; State *state; } Task;
typedef struct Pair { s16 values[2]; } Pair;
extern const Pair D_0040C1E0[4];
extern Assets *g_mode_reset_word_004283B0;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_004960D0[];
extern f32 D_0042803C;
extern void func_002809D0(Task *);
static inline void set_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
static inline void play_sound(s32 channel, s32 track)
{
    func_00145200(channel, 0, *D_004960D0);
    if (*D_004960D0 > 0.0f)
        func_00145040(channel, 0, track, 0);
}
static inline void set_callback(Task *task, void (*callback)(Task *))
{
    task->callback = callback == 0 ? 0 : callback;
}
static inline void show_portrait(State *state, s32 number)
{
    Assets *assets = g_mode_reset_word_004283B0;
    if (state->portrait == 1) {
        state->portrait = 2;
        set_textures(assets->textures, 0x3000);
        if (state->nodes[6])
            collect_render_node_graph(state->nodes[6], 1);
        state->nodes[6] = build_render_node_from_source(assets->model->sources->entries[number], 0.0f);
    }
}
static inline void flip_nodes(State *state)
{
    Assets *assets = g_mode_reset_word_004283B0;
    RenderRecordNode **slots[4] = {&state->nodes[0], &state->nodes[1], &state->nodes[2], &state->nodes[4]};
    s16 numbers[4][2] = {{2, 5}, {8, 11}, {38, 42}, {31, 34}};
    s32 i;
    set_textures(assets->textures, 0x3000);
    for (i = 0; i < 4; i++) {
        if (*slots[i])
            collect_render_node_graph(*slots[i], 1);
        *slots[i] = acquire_render_record_node(assets->model->timelines->entries[numbers[i][state->flipped]], 0.0f);
    }
}
void func_00282B60(Task *task)
{
    State *state = task->state;
    flip_nodes(state);
    show_portrait(state, state->flipped ? 2 : 3);
    play_sound(1, 9);
    if (state->voice)
        func_002BE990(state->voice, state->first, state->second);
    if (state->effect)
        func_002862C0(state->effect);
    switch (state->kind) {
    case 2:
    case 3:
    case 4:
        if (state->window)
            func_00287D70(state->window);
        break;
    case 5:
        if (state->window)
            func_002EC8D0(state->window);
        break;
    case 0:
    case 1:
    case 6:
    case 7:
        break;
    }
    state->time = 60.0f;
    state->nodes[3]->speed = D_0042803C;
    state->state = 7;
    state->step = 3;
    set_callback(task, func_002809D0);
}
