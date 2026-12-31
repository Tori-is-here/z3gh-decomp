#include "m2c_prelude.h"

//@@
#include "m2c_prelude.h"

#include "vu_inline.h"

typedef struct Point {
    f32 x, y, z, w;
    u8 unknown_10[0x10];
} Point;

typedef struct Color {
    f32 r, g, b, a;
    u8 b0, b1, b2, b3;
    s32 unknown_14;
    f32 unknown_18;
    f32 unknown_1C;
} Color;

typedef struct Timeline {
    u8 unknown_00[0xC];
    void *effect;
} Timeline;

typedef struct Assets {
    u8 unknown_00[0x14];
    void **sources;
    u8 unknown_18[4];
    void **timelines;
} Assets;

typedef struct Panel {
    s32 source;
    s32 unknown_04;
    s32 frame;
    s32 unknown_0C;
    s32 track;
    u8 unknown_14[0x1C];
} Panel;

typedef struct Team {
    s32 slot;
    s32 unknown_04;
    s32 items[4];
    u8 unknown_18[8];
} Team;

typedef struct Menu {
    u8 unknown_000[0x24];
    void *window;
    Assets *assets;
    u8 *textures;
    u8 *item_textures;
    u8 unknown_034[0x1C];
    s32 side;
    s32 state;
    Team teams[2];
    Panel background;
    Panel title;
    Panel panels[2];
    u8 unknown_158[0x38];
    s32 frame;
} Menu;

typedef struct Item {
    u8 unknown_00[0xA];
    u8 kind;
    u8 unknown_0B[0x1D];
} Item;

typedef struct Record {
    u8 unknown_00[0x18];
    s16 texture;
    u8 unknown_1A[0x1E];
    f32 scale;
} Record;

extern const Item g_character_action_metadata_records[];
extern Menu *D_004283AC;
extern f32 D_0042803C, D_00427C30;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void queue_zbuf_register_update(u32, u32);
extern void push_render_state_record(const void *);
extern void load_default_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_color_record(const Color *);
extern void apply_render_position_vector(void *);
extern void sample_render_track_c_from_segment_chain(void *, void *, s32, f32);
extern s32 query_render_animation_mask(void *, f32);
extern Record *acquire_render_record_buffer(void *, f32);
extern void func_00271320(Record *, u8 *, s32, s32);
extern void func_002C8490(void *, void *);
extern void func_002C84A0(void *, s16);
extern void render_record_if_active(Record *);
extern void enqueue_render_graph_record(Record *, s32);
extern void build_and_dispatch_render_records_from_source_graph(void *, s32, f32);
extern void prepare_and_render_timeline_record(void *, f32);
extern void apply_render_effect(void *, f32, s32, s32, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline f32 get_time(s32 frame)
{
    return frame * D_0042803C;
}

void func_0027BF80(void)
{
    u8 *textures;
    s32 flags;
    s32 item_flags;
    u8 *item_textures;
    Assets *assets;
    Panel *panels;
    Panel *title;
    s32 side, slot;
    s32 mask;

    textures = D_004283AC->textures;
    flags = 0x11401400;
    item_flags = 0x11401480;
    item_textures = D_004283AC->item_textures;
    use_textures(textures, flags);
    queue_zbuf_register_update(0, 1);
    assets = D_004283AC->assets;
    push_render_state_record(0);
    load_default_render_state_record(0);
    push_render_state_record(0);
    build_and_dispatch_render_records_from_source_graph(assets->sources[D_004283AC->background.source], 1,
                                                        get_time(D_004283AC->background.frame));
    pop_render_state_record();
    panels = D_004283AC->panels;
    for (side = 0; side < 2; side++) {
        s32 frame_timeline = side ? 0x1E : 0x1D;
        s32 cursor_timeline = side ? 0x20 : 0x1F;
        s32 kind_timeline = side ? 0x11 : 0x10;
        s32 item_timeline = side ? 0x22 : 0x21;

        push_render_state_record(0);
        {
            Color color = {0.7f, 0.7f, 0.7f, 1.0f};
            Point position;
            Panel *panel;
            Team *team;
            s32 *frame;

            if (side != D_004283AC->side && D_004283AC->state != 1)
                apply_render_color_record(&color);
            team = &D_004283AC->teams[side];
            panel = &panels[side];
            frame = &panel->frame;
            prepare_and_render_timeline_record(assets->timelines[panel->source], get_time(*frame));
            sample_render_track_c_from_segment_chain(assets->timelines[panel->track], &position, 0, 0.0f);
            position.z = 0.0f;
            position.x *= -1.0f;
            position.y *= -1.0f;
            apply_render_position_vector(&position);
            sample_render_track_c_from_segment_chain(assets->timelines[panel->source], &position, -1,
                                                     get_time(*frame));
            apply_render_position_vector(&position);
            prepare_and_render_timeline_record(assets->timelines[frame_timeline], 0.0f);
            vu_clear(&position);
            position.y = D_00427C30;
            for (slot = 0; slot < 4; slot++) {
                s32 item;

                if (side == D_004283AC->side && slot == team->slot && D_004283AC->state != 1)
                    prepare_and_render_timeline_record(assets->timelines[cursor_timeline], 0.0f);
                item = team->items[slot];
                if (item > 0) {
                    Record *record;
                    const Item *action;

                    action = &g_character_action_metadata_records[item];
                    use_textures(item_textures, item_flags);
                    record = acquire_render_record_buffer(assets->timelines[item_timeline], 0.0f);
                    record->texture = item;
                    func_00271320(record, item_textures, record->texture, 9);
                    record->scale *= 0.8f;
                    render_record_if_active(record);
                    enqueue_render_graph_record(record, 1);
                    use_textures(textures, flags);
                    push_render_state_record(0);
                    if (side == D_004283AC->side && slot == team->slot && D_004283AC->state != 1)
                        apply_render_effect(((Timeline *)assets->timelines[18])->effect,
                                            get_time(D_004283AC->frame), 0, 0, 0);
                    prepare_and_render_timeline_record(assets->timelines[kind_timeline], action->kind & 3);
                    pop_render_state_record();
                }
                apply_render_position_vector(&position);
            }
        }
        pop_render_state_record();
    }
    push_render_state_record(0);
    title = &D_004283AC->title;
    prepare_and_render_timeline_record(assets->timelines[title->source], get_time(title->frame));
    mask = query_render_animation_mask(assets->timelines[title->source], get_time(title->frame));
    if (mask == 0xFF) {
        Point place;

        sample_render_track_c_from_segment_chain(assets->timelines[37], &place, 0, 0.0f);
        func_002C8490(D_004283AC->window, &place);
        func_002C84A0(D_004283AC->window, title->track);
    } else {
        func_002C84A0(D_004283AC->window, -1);
    }
    pop_render_state_record();
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
}
