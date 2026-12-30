#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
extern RenderRecordNode *acquire_render_record_node(void *timeline, f32 value);
extern RenderRecordNode *build_render_node_from_source(void *source, f32 value);
typedef struct Sources { void *entries[32]; } Sources;
typedef struct Timelines { void *entries[400]; } Timelines;
typedef struct Model { u8 unknown_00[0x14]; Sources *sources; void *unknown_18; Timelines *timelines; } Model;
typedef struct State {
    u8 unknown_000[0x10]; Model *model; u8 unknown_014[0xA8];
    RenderRecordNode *header, *footer; RenderRecordNode *built[4];
    RenderRecordNode *corners[4], *rows[8], *sides[2], *marks[3], *edges[2];
    RenderRecordNode *digits[8][10];
    RenderRecordNode *lights[3], *lamps[4], *lines[2];
} State;
extern State *g_mode_reset_word_00428500;
#define TIMELINE(offset, i) state->model->timelines->entries[(offset) / 4 + (i)]
void func_002E04A0(void)
{
    State *state = g_mode_reset_word_00428500;
    s32 i, j;
    state->header = acquire_render_record_node(TIMELINE(0xE0, 0), 0.0f);
    state->footer = acquire_render_record_node(TIMELINE(0x1EC, 0), 0.0f);
    state->built[0] = build_render_node_from_source(state->model->sources->entries[10], 0.0f);
    state->built[1] = build_render_node_from_source(state->model->sources->entries[11], 0.0f);
    state->built[2] = build_render_node_from_source(state->model->sources->entries[12], 0.0f);
    state->built[3] = build_render_node_from_source(state->model->sources->entries[15], 0.0f);
    for (i = 0; i < 4; i++)
        state->corners[i] = acquire_render_record_node(TIMELINE(0x574, i), 0.0f);
    for (i = 0; i < 8; i++)
        state->rows[i] = acquire_render_record_node(TIMELINE(0x2AC, i), 0.0f);
    for (i = 0; i < 2; i++) {
        state->sides[i] = acquire_render_record_node(TIMELINE(0x53C, i), 0.0f);
        state->edges[i] = acquire_render_record_node(TIMELINE(0x52C, i), 0.0f);
    }
    for (i = 0; i < 3; i++)
        state->marks[i] = acquire_render_record_node(TIMELINE(0x520, i), 0.0f);
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 8; j++)
            state->digits[j][i] = acquire_render_record_node(TIMELINE(0x2EC, i), 0.0f);
    }
    for (i = 0; i < 2; i++) {
        state->lines[i] = acquire_render_record_node(TIMELINE(0x10C, i), 0.0f);
        state->lamps[i] = acquire_render_record_node(TIMELINE(0x5F0, i), 0.0f);
    }
    state->lights[0] = acquire_render_record_node(TIMELINE(0x584, 0), 0.0f);
    for (i = 1; i < 3; i++)
        state->lights[i] = acquire_render_record_node(TIMELINE(0x588, i), 0.0f);
}
