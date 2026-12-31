#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Timeline {
    u8 unknown_00[0xC];
    void *effect;
} Timeline;

typedef struct Element {
    s32 unknown_00;
    struct Element *next;
    u8 unknown_08[8];
    void *timeline;
} Element;

typedef struct Assets {
    u8 unknown_00[0x14];
    Element **sources;
    s32 unknown_18;
    Timeline **timelines;
} Assets;

typedef struct Track {
    s32 number;
    s32 unknown_04;
    s32 frame;
    s32 is_hidden;
    s32 option;
    s32 position_frame;
    u8 unknown_18[0x18];
} Track;

typedef struct Menu {
    u8 unknown_000[0x20];
    void *scroll;
    Assets *assets;
    void *textures;
    void *icon_track;
    u8 unknown_030[0x10];
    f32 shade[4];
    s32 selected;
    u8 unknown_054[9];
    u8 flags;
    u8 unknown_05E[0x32];
    Track tracks[8];
} Menu;

typedef struct Record {
    u8 unknown_00[0x20];
    f32 x, y, z;
    struct Record *child;
    struct Record *part;
    u8 unknown_34[0x1C];
    f32 red, green, blue, alpha;
} Record;

typedef struct Placement {
    f32 position[4];
    f32 unknown_10[4];
} Placement;

extern Menu *D_0042838C;
extern f32 *D_00428390;
extern f32 D_0042803C;
extern void *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern Record *acquire_render_record_buffer(void *, f32);
extern void append_render_queue_record(Record *);
extern void apply_render_effect(void *, s32, s32, s32, f32);
extern void apply_render_position_vector(f32 *);
extern void build_and_dispatch_render_records_from_source_graph(void *, s32, f32);
extern Record *build_render_node_from_source(void *, f32);
extern void collect_render_node_graph(Record *, s32);
extern void collect_render_queue_records(Record *);
extern void emit_tiled_quad_packet(f32, s32, f32 *, s32, s32, s32);
extern void enqueue_render_graph_record(Record *, s32);
extern void func_002C8490(void *, Placement *);
extern void func_002C84A0(void *, s16);
extern void load_default_render_state_record(void *);
extern void pop_render_state_record(void);
extern void prepare_and_render_timeline_record(void *, f32);
extern void push_render_state_record(const void *);
extern s32 query_render_animation_mask(void *, f32);
extern void queue_zbuf_register_update(s32, s32);
extern void render_record_if_active(Record *);
extern void sample_render_track_c_from_segment_chain(void *, f32, Placement *, s32);
extern s32 sample_short_time_track_value(void *, f32, s32);
extern void set_resource_translation_context(void *, s32);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void reset_color(Record *record)
{
    f32 alpha = record->alpha;

    record->red = 1.0f;
    record->green = 1.0f;
    record->blue = 1.0f;
    record->alpha = alpha;
}

static inline void attach_record(Record *node, Record **records, s32 number)
{
    f32 depth = node->part->z;

    vu_copy(&node->part->x, &records[number]->x);
    node->part->alpha *= records[number]->alpha;
    node->part->z = depth;
    vu_copy(&node->child->part->x, &records[number]->x);
    node->child->part->alpha *= records[number]->alpha;
    node->child->part->z = depth;
}

static inline s32 get_icon_frame(void *icon_track, Track *track)
{
    s32 frame = 6;

    if (track->option >= 0)
        frame = sample_short_time_track_value(icon_track, track->frame * D_0042803C, track->option);
    return frame;
}

static inline f32 get_time(s32 frame)
{
    return frame * D_0042803C;
}

static inline void play_effect(s32 frame, Timeline *timeline)
{
    f32 time = get_time(frame);

    apply_render_effect(timeline->effect, 0, 0, 0, time);
}

void func_0026FAE0(void)
{
    Assets *assets;
    Record *node;
    Element *element;
    Track *track;
    Record *record;
    Record *icon;
    s32 frame;
    f32 shade;
    s32 j;
    s32 i;
    Track *cursor_track;
    Record *records[4];
    Placement placement;
    Placement cursor;

    use_textures(D_0042838C->textures, 0x11401000);
    queue_zbuf_register_update(0, 1);
    assets = D_0042838C->assets;
    push_render_state_record(0);
    load_default_render_state_record(0);
    build_and_dispatch_render_records_from_source_graph(assets->sources[D_0042838C->tracks[0].number], 1,
                                                        D_0042838C->tracks[0].frame * D_0042803C);
    push_render_state_record(0);
    collect_render_queue_records(
        node = build_render_node_from_source(assets->sources[D_0042838C->tracks[7].number],
                                             D_0042838C->tracks[7].frame * D_0042803C));
    cursor_track = &D_0042838C->tracks[2];
    element = assets->sources[15];
    for (i = 0; i < 4; i++, element = element->next) {
        push_render_state_record(0);
        if (i == D_0042838C->selected && cursor_track->option != 0)
            play_effect(cursor_track->frame, assets->timelines[cursor_track->option]);
        play_effect(cursor_track->frame, assets->timelines[cursor_track->number]);
        records[i] = acquire_render_record_buffer(element->timeline, 0.0f);
        append_render_queue_record(records[i]);
        if (i == D_0042838C->selected) {
            reset_color(records[i]);
            attach_record(node, records, i);
        }
        pop_render_state_record();
    }
    pop_render_state_record();
    build_and_dispatch_render_records_from_source_graph(assets->sources[D_0042838C->tracks[1].number], 1,
                                                        D_0042838C->tracks[1].frame * D_0042803C);
    for (j = 0; j < 4; j++)
        enqueue_render_graph_record(records[j], 1);
    collect_render_node_graph(node, 1);
    push_render_state_record(0);
    track = &D_0042838C->tracks[3];
    if (D_00428390 != NULL && !(D_0042838C->flags & 1))
        apply_render_position_vector(D_00428390);
    record = acquire_render_record_buffer(assets->timelines[track->number], track->frame);
    render_record_if_active(record);
    sample_render_track_c_from_segment_chain(assets->timelines[track->number], track->position_frame,
                                             &placement, -1);
    if (D_00428390 != NULL && !(D_0042838C->flags & 1))
        vu_add(placement.position, placement.position, D_00428390);
    track = &D_0042838C->tracks[5];
    frame = get_icon_frame(D_0042838C->icon_track, track);
    push_render_state_record(0);
    placement.position[2] = 0.0f;
    placement.position[0] = -placement.position[0];
    placement.position[1] = -placement.position[1];
    apply_render_position_vector(placement.position);
    apply_render_position_vector(&record->x);
    icon = acquire_render_record_buffer(assets->timelines[track->number], frame);
    render_record_if_active(icon);
    enqueue_render_graph_record(record, 1);
    enqueue_render_graph_record(icon, 1);
    pop_render_state_record();
    track = &D_0042838C->tracks[4];
    if (track->is_hidden == 0)
        prepare_and_render_timeline_record(assets->timelines[track->number], track->frame);
    pop_render_state_record();
    track = &D_0042838C->tracks[6];
    prepare_and_render_timeline_record(assets->timelines[track->number], track->frame);
    if (query_render_animation_mask(assets->timelines[track->number], track->frame * D_0042803C) == 0xFF) {
        sample_render_track_c_from_segment_chain(assets->timelines[96], 0.0f, &cursor, 0);
        func_002C8490(D_0042838C->scroll, &cursor);
        func_002C84A0(D_0042838C->scroll, track->option);
    } else {
        func_002C84A0(D_0042838C->scroll, -1);
    }
    pop_render_state_record();
    shade = 0.0f;
    if (D_0042838C->shade[3] != shade)
        emit_tiled_quad_packet(shade, 0x902, D_0042838C->shade, -1, 0x44, 0);
    queue_zbuf_register_update(0, 0);
}
