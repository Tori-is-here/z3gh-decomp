#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
extern RenderRecordNode *acquire_render_record_node(void *timeline, f32 value);
extern RenderRecordNode *build_render_node_from_source(void *source, f32 value);
extern void collect_render_node_graph(RenderRecordNode *node, s32 mode);
extern void set_resource_translation_context(u8 *, s32);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_002FF0A0(u8 *state);
typedef struct Sources { void *entries[32]; } Sources;
typedef struct Timelines { void *entries[400]; } Timelines;
typedef struct Model { u8 unknown_00[0x14]; Sources *sources; void *unknown_18; Timelines *timelines; } Model;
typedef struct Assets { u8 unknown_00[0xC]; Model *model; u8 *textures; } Assets;
typedef struct State { RenderRecordNode *nodes[3]; s16 style, mode, selection; f32 time; } State;
typedef struct Task { u8 unknown_00[0x1C]; void (*callback)(struct Task *); u8 unknown_20[0x10]; State *state; } Task;
typedef struct Pad { u16 pressed; u8 unknown_02[0xB6]; } Pad;
extern Assets *D_0042854C;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_004960D0[];
extern s8 D_0046A5D6[];
extern u8 D_0058664E[];
extern void func_002FF1B0(Task *);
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
static inline void *get_timeline(Assets *assets, u32 number)
{
    return assets->model->timelines->entries[number];
}
static inline void show_selection(State *state)
{
    Assets *assets = D_0042854C;
    switch (state->style) {
    case 0:
    case 4:
    case 6:
        set_textures(assets->textures, 0x5000);
        if (state->nodes[2])
            collect_render_node_graph(state->nodes[2], 1);
        state->nodes[2] = acquire_render_record_node(get_timeline(assets, state->selection + 64), 0.0f);
        break;
    }
}
static inline void close(State *state)
{
    Assets *assets = D_0042854C;
    set_textures(assets->textures, 0x5000);
    if (state->nodes[0])
        collect_render_node_graph(state->nodes[0], 1);
    state->nodes[0] = acquire_render_record_node(get_timeline(assets, 60), 0.0f);
    switch (state->style) {
    case 0:
    case 4:
    case 6:
        if (state->nodes[1])
            collect_render_node_graph(state->nodes[1], 1);
        state->nodes[1] = build_render_node_from_source(assets->model->sources->entries[5], 0.0f);
        if (state->nodes[2]) {
            collect_render_node_graph(state->nodes[2], 1);
            state->nodes[2] = 0;
        }
        break;
    }
    state->mode = 3;
    state->time = 30.0f;
}
void func_002FF220(Task *task)
{
    State *state = task->state;
    u16 pressed;
    func_002FF0A0((u8 *)state);
    pressed = ((Pad *)D_0058664E)[*D_0046A5D6].pressed;
    if (pressed & 0x4000) {
        close(state);
        play_sound(0, 3);
        set_callback(task, func_002FF1B0);
    } else if (pressed & 0x50) {
        switch (state->style) {
        case 0:
        case 4:
        case 6:
            if (state->selection)
                state->selection = 0;
            else
                state->selection = 1;
            play_sound(0, 2);
            show_selection(state);
            break;
        }
    }
}
