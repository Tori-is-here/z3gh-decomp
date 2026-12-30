#include "m2c_prelude.h"

extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0054188C[];
extern f32 D_00541890[];
extern void set_resource_translation_context(u8 *, s32);
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void build_and_dispatch_render_records_from_source_graph(void *, s32, f32);
extern void prepare_and_render_timeline_record(void *, f32);
extern void build_render_record_from_timeline(void *, void *, f32);
extern void render_record_if_active(void *);
typedef struct Assets {
    u8 unknown_00[0x14];
    void **sources;
    u8 unknown_18[4];
    void **timelines;
} Assets;
typedef struct Panel {
    u8 unknown_0000[0x1164];
    u8 *textures;
    Assets *assets;
} Panel;
extern Panel *D_00427A04;
typedef struct Record {
    u8 unknown_00[0x24];
    f32 y;
    u8 unknown_28[0xC];
    f32 left;
    u8 unknown_38[4];
    f32 height;
    u8 unknown_40[4];
    f32 top;
    u8 unknown_48[4];
    f32 bottom;
    u8 unknown_50[0x10];
} Record;
typedef struct State {
    u8 unknown_00[0x10];
    s16 buttons;
    u8 unknown_12[2];
    s32 selected;
    s32 count;
    u8 unknown_1C[8];
    f32 time;
} State;
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

/* Draws the arrows of the scroll bar and its thumb, which slides from the
 * previous entry to the selected one. */
void func_00221A80(State *state)
{
    Panel *panel = D_00427A04;
    s32 selected = state->selected;
    f32 length;
    f32 range;
    f32 position;
    f32 target;
    f32 distance;
    Record record;

    use_textures(panel->textures, 0x4040000);
    push_render_state_record(0);
    build_and_dispatch_render_records_from_source_graph(panel->assets->sources[3], 1, 0.0f);
    pop_render_state_record();
    push_render_state_record(0);
    if (state->buttons & 1)
        prepare_and_render_timeline_record(panel->assets->timelines[31], state->time);
    else
        prepare_and_render_timeline_record(panel->assets->timelines[30], 0.0f);
    pop_render_state_record();
    push_render_state_record(0);
    if (state->buttons & 2)
        prepare_and_render_timeline_record(panel->assets->timelines[62], state->time);
    else
        prepare_and_render_timeline_record(panel->assets->timelines[61], 0.0f);
    pop_render_state_record();
    length = 188.0f / state->count * 7.0f;
    range = 188.0f - length;
    position = range / (state->count - 7);
    if (state->buttons & 1) {
        target = position * selected;
        distance = target > D_0054188C[0] ? D_0054188C[0] + 188.0f - target : D_0054188C[0] - target;
        position = D_0054188C[0] - distance * state->time / 8.0f;
        if (position < 0.0f)
            position = 0.0f;
        if (position + length > 188.0f)
            position = range;
    } else if (state->buttons & 2) {
        target = position * selected;
        distance = target < D_0054188C[0] ? target + 188.0f - D_0054188C[0] : target - D_0054188C[0];
        position = distance * state->time / 8.0f + D_0054188C[0];
        if (position + length > 188.0f)
            position = range;
        if (position < 0.0f)
            position = 0.0f;
    } else {
        position *= selected;
        D_0054188C[0] = position;
    }
    D_00541890[0] = position;
    push_render_state_record(0);
    build_render_record_from_timeline(panel->assets->timelines[28], &record, 0.0f);
    pop_render_state_record();
    record.height = 8.0f;
    record.y = position + 66.0f;
    record.left = 0.0f;
    record.top = 0.0f;
    record.bottom = 8.0f;
    render_record_if_active(&record);
    record.y += 8.0f;
    record.height = length;
    record.bottom = 24.0f;
    record.top = 8.0f;
    render_record_if_active(&record);
    record.y = length + record.y;
    record.height = 8.0f;
    record.top = 24.0f;
    record.bottom = 32.0f;
    render_record_if_active(&record);
}
