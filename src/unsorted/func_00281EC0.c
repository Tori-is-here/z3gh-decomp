#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct RenderRecordNode RenderRecordNode;

typedef struct Sources {
    void *entries[32];
} Sources;

typedef struct Timelines {
    void *entries[400];
} Timelines;

typedef struct Model {
    u8 unknown_00[0x14];
    Sources *sources;
    void *unknown_18;
    Timelines *timelines;
} Model;

typedef struct Assets {
    u8 unknown_00[8];
    Model *model;
    u8 *textures;
} Assets;

typedef struct State {
    s8 state;
    s8 portrait;
    u8 unknown_02[2];
    s8 first;
    s8 second;
    u8 flags;
    u8 flipped;
    u8 unknown_08[0x24];
    void *effect;
    void *voice;
    u8 unknown_34[0x18];
    RenderRecordNode *top;
    RenderRecordNode *picture;
    f32 time;
    u8 unknown_58[0x10];
    f32 sound_time;
} State;

typedef struct Task {
    u8 unknown_00[0x30];
    State *state;
} Task;

extern Assets *g_mode_reset_word_004283B0;
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s16 D_00422B30[];
extern f32 D_004960D0[];
extern f32 D_0042803C;
extern RenderRecordNode *acquire_render_record_node(void *timeline, f32 value);
extern RenderRecordNode *build_render_node_from_source(void *source, f32 value);
extern void collect_render_node_graph(RenderRecordNode *node, s32 mode);
extern void set_resource_translation_context(u8 *, s32);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_0027F4B0(State *);
extern void *func_00286390(u16, s32);
extern void *func_002BEA80(u16, s32, s32);
extern void func_00281470();
extern void func_00281910();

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

static inline void show_portrait(State *state, s32 number)
{
    Assets *assets = g_mode_reset_word_004283B0;

    if (state->portrait != 1) {
        state->portrait = 1;
        set_textures(assets->textures, 0x3000);
        if (state->picture)
            collect_render_node_graph(state->picture, 1);
        state->picture = build_render_node_from_source(assets->model->sources->entries[number], 0.0f);
    }
}

static inline RenderRecordNode *get_timeline(Assets *assets, s32 index)
{
    return acquire_render_record_node(assets->model->timelines->entries[index], 0.0f);
}

static inline s32 is_large(State *state)
{
    return (state->flags & 8) == 0 ? 0 : 1;
}

void func_00281EC0(Task *task)
{
    Assets *assets = g_mode_reset_word_004283B0;
    State *state = task->state;
    u16 side;

    func_0027F4B0(state);
    if (state->sound_time < 30.0f) {
        state->sound_time += D_0042803C;
        if (!(state->sound_time < 30.0f))
            play_sound(1, 9);
    }
    state->time -= D_0042803C;
    if (state->time <= 0.0f) {
        side = 0;
        if (state->flipped)
            side |= 1;
        if (!(state->flags & 8))
            show_portrait(state, !state->flipped);
        set_textures(assets->textures, 0x3000);
        state->top = get_timeline(assets, state->first + 0x69);
        state->effect = func_00286390(side, state->first);
        state->voice = func_002BEA80(side, D_00422B30[state->first], state->second);
        if (is_large(state)) {
            state->state = 5;
            set_task_callback(task, func_00281470);
        } else {
            state->state = 4;
            set_task_callback(task, func_00281910);
        }
        return;
    }
}
