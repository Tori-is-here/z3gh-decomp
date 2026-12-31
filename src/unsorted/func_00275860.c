#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Record {
    u8 unknown_00[0x20];
    f32 x, y, z;
    u8 unknown_2C[8];
    f32 top;
    u8 unknown_38[4];
    f32 bottom;
} Record;

typedef struct Nodes {
    u8 unknown_00[0xC];
    void *cursor;
} Nodes;

typedef struct Timelines {
    void *entries[10];
    Nodes *nodes;
} Timelines;

typedef struct Source {
    u8 unknown_00[0x1C];
    void **timelines;
} Source;

typedef struct Track {
    s32 index;
    s32 unknown_04;
    s32 tick;
    s32 hidden;
    u8 unknown_10[0x20];
} Track;

typedef struct Item {
    s32 number;
    u8 unknown_04[3];
    u8 is_new;
} Item;

typedef struct Menu {
    u8 unknown_000[0x20];
    Source *source;
    u8 *textures;
    u8 unknown_028[0x20];
    s32 cursor;
    s32 first;
    u8 unknown_050[8];
    s32 count;
    u8 unknown_05C[0x18];
    Track tracks[8];
    u8 unknown_1F4[0x568];
    Item items[1];
} Menu;

extern Menu *D_0042839C;
extern f32 D_0042803C, D_00427C28;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void queue_zbuf_register_update(u32, u32);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void load_default_render_state_record(s32);
extern void apply_render_position_vector(void *);
extern Record *acquire_render_record_buffer(void *, f32);
extern void enqueue_render_graph_record(Record *, s32);
extern void render_record_if_active(Record *);
extern void prepare_and_render_timeline_record(void *, f32);
extern void queue_gs_scissor_rect(void *, u32);
extern void apply_render_effect(void *, f32, s32, s32, s32);
extern void func_00274580(void);
extern void func_00274850(void);
extern void func_00274A50(void);
extern void func_00274F30(void);
extern void func_00275180(Item *);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_track(Source *source, Track *track)
{
    prepare_and_render_timeline_record(source->timelines[track->index], track->tick * D_0042803C);
    track->tick++;
}

static inline void place_at_origin(Source *source, Track *track)
{
    Record *record = acquire_render_record_buffer(source->timelines[1], 0.0f);
    push_render_state_record(0);
    record->x = -record->x;
    record->y = -record->y;
    record->z = 0.0f;
    apply_render_position_vector(&record->x);
    enqueue_render_graph_record(record, 1);
}

static inline void clip_list(Source *source)
{
    f32 rect[4];
    Record *record = acquire_render_record_buffer(source->timelines[57], 0.0f);
    rect[0] = 0.0f;
    rect[1] = record->y + record->top;
    rect[2] = 800.0f;
    rect[3] = record->y + record->bottom;
    queue_gs_scissor_rect(rect, 0);
    enqueue_render_graph_record(record, 1);
}

static inline void draw_items(f32 *position)
{
    s32 i;
    position[1] = D_00427C28;
    push_render_state_record(0);
    for (i = 1; i <= 9; i++) {
        func_00275180(&D_0042839C->items[i]);
        apply_render_position_vector(position);
    }
    pop_render_state_record();
}

static inline void draw_bar(void)
{
    Record *record;
    push_render_state_record(0);
    record = acquire_render_record_buffer(D_0042839C->source->timelines[15], 0.0f);
    {
        f32 step = record->bottom / D_0042839C->count;
        record->y += step * D_0042839C->first;
    }
    record->bottom /= D_0042839C->count / 9.0f;
    render_record_if_active(record);
    enqueue_render_graph_record(record, 1);
    pop_render_state_record();
}

void func_00275860(void)
{
    Source *source;
    s32 is_new;
    Record *frame;
    Item *item;
    Track *other;
    Track *track;
    f32 position[4] __attribute__((aligned(16)));

    func_00274580();
    use_textures(D_0042839C->textures, 0x11401300);
    queue_zbuf_register_update(0, 1);
    source = D_0042839C->source;
    push_render_state_record(0);
    load_default_render_state_record(0);
    vu_clear(position);
    track = &D_0042839C->tracks[0];
    place_at_origin(source, track);
    push_render_state_record(0);
    load_default_render_state_record(0);
    frame = acquire_render_record_buffer(source->timelines[track->index], track->tick * D_0042803C);
    track->tick++;
    pop_render_state_record();
    apply_render_position_vector(&frame->x);
    clip_list(source);
    prepare_and_render_timeline_record(source->timelines[57], 0.0f);
    prepare_and_render_timeline_record(source->timelines[58], 0.0f);
    func_00274850();
    is_new = 0;
    other = &D_0042839C->tracks[3];
    item = &D_0042839C->items[D_0042839C->cursor + 1];
    push_render_state_record(0);
    position[1] = D_00427C28 * D_0042839C->cursor;
    apply_render_position_vector(position);
    if (item->is_new)
        is_new = 1;
    apply_render_effect(((Timelines *)source->timelines)->nodes->cursor, is_new, 0, 0, 0);
    prepare_and_render_timeline_record(source->timelines[other->index], other->tick * D_0042803C);
    pop_render_state_record();
    other->tick++;
    draw_items(position);
    func_00274F30();
    func_00274A50();
    queue_gs_scissor_rect(0, 0);
    render_record_if_active(frame);
    enqueue_render_graph_record(frame, 1);
    draw_track(source, &D_0042839C->tracks[1]);
    draw_track(source, &D_0042839C->tracks[2]);
    prepare_and_render_timeline_record(source->timelines[59], 0.0f);
    if (D_0042839C->count >= 10)
        draw_bar();
    pop_render_state_record();
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
}
