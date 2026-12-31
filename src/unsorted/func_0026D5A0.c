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
    s32 options[3];
    s32 option_frames[3];
    s32 highlight;
    s32 unknown_2C;
} Track;

typedef struct Menu {
    u8 unknown_000[0x20];
    void *scroll;
    Assets *assets;
    void *textures;
    void *icon_track;
    u8 unknown_030[0x10];
    f32 shade[4];
    s32 player;
    s32 selected;
    u8 unknown_058[0x38];
    Track tracks[10];
} Menu;

typedef struct Record {
    u8 unknown_00[0x20];
    f32 x, y, z;
    struct Record *child;
    struct Record *part;
    s32 unknown_34;
    f32 width;
    u8 unknown_3C[0xC];
    f32 other_width;
    s32 unknown_4C;
    f32 red, green, blue, alpha;
} Record;

typedef struct Placement {
    f32 position[4];
    f32 unknown_10[4];
} Placement;

typedef struct Item {
    u8 unknown_00[0xD];
    u8 kind;
    u8 unknown_0E[0x1A];
} Item;

typedef struct Save {
    u8 unknown_0000[0xD45D];
    u8 owned[0x263];
} Save;

extern Menu *D_0042838C;
extern Item g_character_action_metadata_records[];
extern Save D_00543C90[2];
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
    node->part->y = records[number]->y;
    node->part->alpha *= records[number]->alpha;
    node->child->part->y = records[number]->y;
    node->child->part->alpha *= records[number]->alpha;
}

static inline s32 get_icon_frame(void *icon_track, Track *track)
{
    s32 frame = 6;

    if (track->options[0] >= 0)
        frame = sample_short_time_track_value(icon_track, track->frame * D_0042803C, track->options[0]);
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

static inline s32 get_owned_percent(u8 *flags)
{
    Item *item = g_character_action_metadata_records;
    s32 owned = 0;
    s32 total = 0;
    s32 i;

    for (i = 0; i < 595; i++, item++, flags++) {
        if (item->kind > 0) {
            total++;
            if (*flags)
                owned++;
        }
    }
    return owned * 100 / total;
}

/* Draws the capsule list screen with its tabs, icons and progress bar. */
void func_0026D5A0(void)
{
    s32 title;
    Record *icon;
    s32 bar_number;
    Assets *assets;
    s32 percent;
    s32 frame_number;
    f32 scale;
    s32 i;
    s32 n;
    Record *records[3];
    Record *bar;
    s32 panel_number;
    Record *node;
    Record *panel;
    s32 frame;
    s32 j;
    Placement placement;
    Element *element;
    Track *bonus_track;
    Track *track;
    Record *record;
    f32 shade;
    Placement cursor;
    Record *others[3];
    f32 position[4];

    use_textures(D_0042838C->textures, 0x11401000);
    queue_zbuf_register_update(0, 1);
    assets = D_0042838C->assets;
    push_render_state_record(0);
    load_default_render_state_record(0);
    track = &D_0042838C->tracks[0];
    build_and_dispatch_render_records_from_source_graph(assets->sources[track->number], 1,
                                                        track->frame * D_0042803C);
    push_render_state_record(0);
    track = &D_0042838C->tracks[7];
    node = build_render_node_from_source(assets->sources[track->number], track->frame * D_0042803C);
    collect_render_queue_records(node);
    track = &D_0042838C->tracks[8];
    element = assets->sources[16];
    for (i = 0; i < 3; i++, element = element->next) {
        push_render_state_record(0);
        if (track->options[i] != 0)
            play_effect(track->option_frames[i], assets->timelines[track->options[i]]);
        if (i == D_0042838C->selected && track->highlight != 0)
            play_effect(track->frame, assets->timelines[track->highlight]);
        else
            play_effect(track->frame, assets->timelines[track->number]);
        records[i] = acquire_render_record_buffer(element->timeline, 0.0f);
        append_render_queue_record(records[i]);
        if (i == D_0042838C->selected)
            reset_color(records[i]);
        pop_render_state_record();
    }
    track = &D_0042838C->tracks[2];
    element = assets->sources[17];
    for (n = 0; n < 3; n++, element = element->next) {
        push_render_state_record(0);
        if (n == D_0042838C->selected && track->options[0] != 0)
            play_effect(track->frame, assets->timelines[track->options[0]]);
        else
            play_effect(track->frame, assets->timelines[track->number]);
        others[n] = acquire_render_record_buffer(element->timeline, 0.0f);
        append_render_queue_record(others[n]);
        if (n == D_0042838C->selected) {
            reset_color(others[n]);
            attach_record(node, others, n);
        }
        pop_render_state_record();
    }
    pop_render_state_record();
    track = &D_0042838C->tracks[1];
    build_and_dispatch_render_records_from_source_graph(assets->sources[track->number], 1,
                                                        track->frame * D_0042803C);
    collect_render_node_graph(node, 1);
    for (j = 0; j < 3; j++) {
        enqueue_render_graph_record(records[j], 1);
        enqueue_render_graph_record(others[j], 1);
    }
    track = &D_0042838C->tracks[3];
    record = acquire_render_record_buffer(assets->timelines[track->number], track->frame);
    render_record_if_active(record);
    sample_render_track_c_from_segment_chain(assets->timelines[track->number], track->options[1], &placement,
                                             -1);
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
        prepare_and_render_timeline_record(assets->timelines[track->number], track->frame * D_0042803C);
    track = &D_0042838C->tracks[6];
    prepare_and_render_timeline_record(assets->timelines[track->number], track->frame * D_0042803C);
    frame = query_render_animation_mask(assets->timelines[track->number], track->frame * D_0042803C);
    if (frame == 0xFF) {
        sample_render_track_c_from_segment_chain(assets->timelines[96], 0.0f, &cursor, 0);
        func_002C8490(D_0042838C->scroll, &cursor);
        func_002C84A0(D_0042838C->scroll, track->options[0]);
    } else {
        func_002C84A0(D_0042838C->scroll, -1);
    }
    bonus_track = &D_0042838C->tracks[9];
    if (bonus_track->number != 0) {
        if (D_0042838C->player == 0) {
            title = 77;
            bar_number = 81;
            frame_number = 79;
            panel_number = 84;
        } else {
            title = 77;
            bar_number = 88;
            frame_number = 86;
            panel_number = 91;
        }
    } else {
        if (D_0042838C->player == 0) {
            title = 76;
            bar_number = 80;
            frame_number = 78;
            panel_number = 82;
        } else {
            title = 76;
            bar_number = 87;
            frame_number = 85;
            panel_number = 89;
        }
    }
    percent = get_owned_percent(D_00543C90[D_0042838C->player].owned);
    scale = percent / 100.0f;
    record = acquire_render_record_buffer(assets->timelines[84], 0.0f);
    position[0] = -record->x;
    position[1] = -record->y;
    position[2] = 0.0f;
    position[3] = 1.0f;
    enqueue_render_graph_record(record, 1);
    panel = acquire_render_record_buffer(assets->timelines[panel_number], bonus_track->frame * D_0042803C);
    render_record_if_active(panel);
    prepare_and_render_timeline_record(assets->timelines[title], bonus_track->frame * D_0042803C);
    bar = acquire_render_record_buffer(assets->timelines[bar_number], bonus_track->frame * D_0042803C);
    bar->width *= scale;
    bar->other_width *= scale;
    render_record_if_active(bar);
    enqueue_render_graph_record(bar, 1);
    prepare_and_render_timeline_record(assets->timelines[frame_number], bonus_track->frame * D_0042803C);
    push_render_state_record(0);
    apply_render_position_vector(position);
    apply_render_position_vector(&panel->x);
    enqueue_render_graph_record(panel, 1);
    build_and_dispatch_render_records_from_source_graph(assets->sources[14], 1, percent);
    pop_render_state_record();
    pop_render_state_record();
    shade = 0.0f;
    if (D_0042838C->shade[3] != shade)
        emit_tiled_quad_packet(shade, 0x902, D_0042838C->shade, -1, 0x44, 0);
    queue_zbuf_register_update(0, 0);
}
