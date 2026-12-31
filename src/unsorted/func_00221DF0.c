#include "m2c_prelude.h"
#include "vector4.h"

typedef struct RenderRecord {
    f32 angle;
    u32 flags;
    s32 blend;
    u32 clip;
    u8 *resource;
    s32 resource_flags;
    s16 resource_id, resource_group;
    u8 red, green, blue, alpha;
    Vector4 position;
    f32 left, top, right, bottom;
    f32 min_u, min_v, max_u, max_v;
    Vector4 color;
} RenderRecord;

typedef struct Timelines {
    u8 unknown_00[0x14];
    void **graphs;
    u8 unknown_18[4];
    void **items;
} Timelines;

typedef struct Runtime {
    u8 unknown_0000[0x10B0];
    s32 flags;
    u8 unknown_10B4[0xC];
    s16 player;
    s16 profile;
    u8 unknown_10C4[0x88];
    void *characters[2];
    u8 unknown_1154[0x10];
    void *archive;
    Timelines *timelines;
} Runtime;

typedef struct Panel {
    u8 unknown_00[0xA];
    s16 cursor;
    u8 unknown_0C[4];
    s16 direction;
    s32 top;
    s32 count;
    u8 unknown_1C[8];
    f32 move_time;
} Panel;

typedef struct Browser {
    u8 unknown_00[0x1C];
    f32 previous_offset, offset;
} Browser;

extern Runtime *D_00427A04;
extern void *D_004282F8;
extern u32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern Browser D_00541870;
extern void build_render_record_from_timeline(void *, void *, f32);
extern void pop_render_state_record(void);
extern void prepare_and_render_timeline_record(void *, f32);
extern void push_render_state_record(const void *);
extern void render_record_if_active(void *);
extern void set_resource_translation_context(void *, s32);

static inline void use_textures(void *archive, s32 flags)
{
    D_004282F8 = archive;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(archive, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline s32 get_selected(Panel *panel)
{
    s32 count = panel->count;
    s32 index = panel->top + panel->cursor;

    if (index >= count)
        index -= count;
    return index;
}

/* Draws the scroll bar of a list that wraps around. The thumb is split in two
 * while it moves over the end. */
void func_00221DF0(Panel *panel)
{
    Runtime *runtime = D_00427A04;
    s32 selected = get_selected(panel);
    f32 lengths[2];
    f32 positions[2];
    RenderRecord record;
    s32 count;
    s32 i;

    use_textures(runtime->archive, 0x4040000);
    push_render_state_record(NULL);
    prepare_and_render_timeline_record(runtime->timelines->items[29], 0.0f);
    pop_render_state_record();
    push_render_state_record(NULL);
    if (panel->direction & 1)
        prepare_and_render_timeline_record(runtime->timelines->items[31], panel->move_time);
    else
        prepare_and_render_timeline_record(runtime->timelines->items[30], 0.0f);
    pop_render_state_record();
    push_render_state_record(NULL);
    if (panel->direction & 2)
        prepare_and_render_timeline_record(runtime->timelines->items[33], panel->move_time);
    else
        prepare_and_render_timeline_record(runtime->timelines->items[32], 0.0f);
    pop_render_state_record();
    count = 1;
    if (panel->count <= 6) {
        positions[0] = 0.0f;
        lengths[0] = 296.0f;
    } else {
        f32 target;
        f32 distance;
        f32 length = 296.0f / panel->count;

        lengths[0] = length;
        if (panel->direction & 1) {
            target = length * selected;
            distance = target > D_00541870.previous_offset ? 296.0f + D_00541870.previous_offset - target
                                                           : D_00541870.previous_offset - target;
            positions[0] = D_00541870.previous_offset - distance * panel->move_time / 8.0f;
            if (positions[0] < 0.0f)
                positions[0] += 296.0f;
            if (positions[0] + lengths[0] > 296.0f) {
                lengths[1] = positions[0] + lengths[0] - 296.0f;
                positions[1] = 0.0f;
                count++;
                lengths[0] -= lengths[1];
                positions[0] = 296.0f - lengths[0];
            }
        } else if (panel->direction & 2) {
            target = length * selected;
            distance = target < D_00541870.previous_offset ? 296.0f + target - D_00541870.previous_offset
                                                           : target - D_00541870.previous_offset;
            positions[0] = D_00541870.previous_offset + distance * panel->move_time / 8.0f;
            if (positions[0] + lengths[0] > 296.0f)
                positions[0] -= 296.0f;
            if (positions[0] < 0.0f) {
                positions[1] = 0.0f;
                count++;
                lengths[1] = lengths[0] + positions[0];
                lengths[0] = -positions[0];
                positions[0] = 296.0f - lengths[0];
            }
        } else {
            positions[0] = D_00541870.previous_offset = length * selected;
        }
        D_00541870.offset = positions[0];
    }
    push_render_state_record(NULL);
    build_render_record_from_timeline(runtime->timelines->items[28], &record, 0.0f);
    pop_render_state_record();
    for (i = 0; i < count; i++) {
        record.top = 0.0f;
        record.bottom = 8.0f;
        record.position.v[1] = 66.0f + positions[i];
        record.min_v = 0.0f;
        record.max_v = 8.0f;
        render_record_if_active(&record);
        record.position.v[1] += 8.0f;
        record.min_v = 8.0f;
        record.max_v = 24.0f;
        record.bottom = lengths[i];
        render_record_if_active(&record);
        record.position.v[1] += lengths[i];
        record.bottom = 8.0f;
        record.min_v = 24.0f;
        record.max_v = 32.0f;
        render_record_if_active(&record);
    }
}
