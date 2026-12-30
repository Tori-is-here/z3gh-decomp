#include "m2c_prelude.h"

typedef struct RenderRecordNode RenderRecordNode;
extern RenderRecordNode *acquire_render_record_node(void *timeline, f32 value);
extern void collect_render_node_graph(RenderRecordNode *node, s32 mode);
extern void func_002E84B0(void);
extern void func_002E83A0(void);
extern void func_00320C30(s32 index, u32 flags, s32 set);
extern void store_render_scalar_scaled_by_255(f32 value);
extern void adjust_gs_display_origin(s32 x, s32 y);
extern void set_audio_route_gain(s32 route, f32 gain);
extern s32 call_sif_rpc_operation_0x1c(s32 mode);
extern void func_00161300(s32 mode);
extern void *memcpy(void *, const void *, u32);
typedef struct Timelines {
    void *entries[400];
} Timelines;
typedef struct Model {
    u8 unknown_00[0x1C];
    Timelines *timelines;
} Model;
typedef struct Slider {
    s32 *value;
    s32 *first;
    s32 *second;
    s32 kind;
    s32 width;
    s32 height;
} Slider;
typedef struct State {
    u8 unknown_000[0x10];
    Model *model;
    u8 unknown_014[0x70];
    RenderRecordNode *nodes[223];
    s16 *selections[3];
    u8 unknown_40C[0x10];
    Slider slider;
    s32 levels[2];
    u8 unknown_43C[0xC];
    s16 brightness;
} State;
typedef struct Controller {
    s8 kind;
    s8 vibration;
    s8 buttons[8];
} Controller;
typedef struct Options {
    u8 unknown_00[6];
    Controller controllers[2];
    u8 unknown_1A[4];
    s16 x;
    s16 y;
    u8 unknown_22[0xA];
    s16 brightness;
    s16 unknown_2E;
    s32 stereo;
    f32 music;
    f32 effects;
    f32 voices;
} Options;
typedef struct Profile {
    u8 unknown_00000[0x2BAD4];
    s8 buttons[2][10];
} Profile;
extern u8 D_00496098[];
extern s16 D_004960C4[];
extern Profile D_0046A5B0;
extern s8 D_0040FD60[][8];
extern State *g_mode_reset_word_00428500;
static inline void replace_node(s32 number, State *owner, s32 index)
{
    RenderRecordNode **slot = &owner->nodes[number];
    State *state = g_mode_reset_word_00428500;
    if (*slot)
        collect_render_node_graph(*slot, 1);
    *slot = acquire_render_record_node(state->model->timelines->entries[index], 0.0f);
}

void func_002E80C0(void)
{
    s32 index;
    Options *options;
    State *state;
    func_002E84B0();
    func_002E83A0();
    g_mode_reset_word_00428500->brightness = D_004960C4[0];
    options = (Options *)D_00496098;
    {
        State *state = g_mode_reset_word_00428500;
        state->levels[0] = options->music * 255.0f;
        state->levels[1] = options->effects * 255.0f;
        state->slider.value = &options->stereo;
        state->slider.first = &state->levels[0];
        state->slider.second = &state->levels[1];
        state->slider.kind = 2;
        state->slider.width = 256;
        state->slider.height = 256;
    }
    for (index = 0; index < 2; index++) {
        if (options->controllers[index].kind == 2) {
            memcpy(D_0046A5B0.buttons[index], options->controllers[index].buttons, 8);
        } else {
            memcpy(D_0046A5B0.buttons[index], D_0040FD60[options->controllers[index].kind], 8);
        }
        func_00320C30(index, 1, options->controllers[index].vibration);
    }

    store_render_scalar_scaled_by_255(D_004960C4[0]);
    options = (Options *)D_00496098;
    adjust_gs_display_origin(options->x, options->y);
    options = (Options *)D_00496098;
    set_audio_route_gain(0, options->music);
    for (index = 1; index < 4; index++)
        set_audio_route_gain(index, options->voices);

    if (!options->stereo) {
        func_00161300(1);
        call_sif_rpc_operation_0x1c(0);
    } else {
        func_00161300(0);
        call_sif_rpc_operation_0x1c(1);
    }
    {
        State *state = g_mode_reset_word_00428500;
        s32 first[3] = {80, 93, 88};
        s32 k = 0;
        for (; k < 3; k++)
            replace_node(k + 4, state, *state->selections[k] + first[k]);
    }
    state = g_mode_reset_word_00428500;
    index = 165;
    replace_node(index, state, 106 - *state->slider.value);
}
