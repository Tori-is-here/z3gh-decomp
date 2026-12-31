#include "m2c_prelude.h"

typedef struct Node Node;

typedef struct Slot {
    s32 flags;
    u8 unknown_04[0x20];
    f32 flash_time;
    f32 warning_time;
    u8 unknown_2C[4];
    f32 intro_time;
    f32 step, count;
    f32 frame_time;
} Slot;

typedef struct Player {
    s16 kind;
    u8 unknown_02[6];
    s32 health;
    u8 unknown_0C[0x34];
    s16 portrait;
} Player;

typedef struct Form {
    u8 unknown_00[0x1E];
    s16 number;
} Form;

typedef struct Mode {
    s16 kind;
} Mode;

typedef struct Source {
    u8 unknown_00[0x14];
    void **nodes;
    u8 unknown_18[4];
    void **timelines;
} Source;

typedef struct Globals {
    u8 unknown_0000[0x10EC];
    void *portrait_textures;
    u8 unknown_10F0[4];
    Source *portraits;
    u8 unknown_10F8[0x18];
    void *textures;
    Source *source;
} Globals;

typedef struct Color {
    u8 red, green, blue, alpha;
} Color;

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Record {
    u8 unknown_00[4];
    s32 flags;
    u8 unknown_08[0x14];
    Color offset;
    Vector position;
    u8 unknown_30[0x20];
    Vector color;
} Record;

typedef struct Gauge {
    Record *bar;
    Record *frame;
    Record *icon;
    u8 unknown_0C[4];
    void *record;
    f32 levels[7];
    s32 is_empty[7];
    u8 unknown_4C[4];
    Node *portrait;
    u8 unknown_54[0x10];
} Gauge;

typedef struct Panel {
    u8 unknown_000[0x210];
    Gauge gauges[4];
} Panel;

typedef struct PositionSample {
    Vector position;
    f32 unknown_10[4];
} PositionSample;

typedef struct ColorSample {
    Vector color;
    Color offset;
    f32 unknown_14[3];
} ColorSample;

extern Globals *D_00427A04;
extern Panel D_00541CE0;
extern void *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern f32 D_00428304;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void func_0021E130(Node *, u32);
extern s32 func_0021EA20(s32);
extern Form *func_0021EA30(s32);
extern void func_0021EA50(s32);
extern Mode *func_0021EC30(void);
extern Slot *func_0021EC40(s32);
extern Player *func_0021EC70(s32);
extern void func_00241850(s32);
extern Node *build_render_node_from_source(void *, f32);
extern void build_render_record_from_timeline(void *, void *, f32);
extern void collect_render_node_graph(Node *, s32);
extern void pop_render_state_record(void);
extern void push_render_state_record(void *);
extern void sample_render_track_c_from_segment_chain(void *, void *, s32, f32);
extern void sample_render_track_d_from_segment_chain(void *, void *, s32, f32);
extern void set_render_record_value(Node *, s32, f32);
extern void set_resource_translation_context(void *, s32);
extern void update_render_animation_node(Node *);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void set_position(Record *record, Vector *position)
{
    record->position.x = position->x;
    record->position.y = position->y;
    record->position.z = position->z;
    record->position.w = position->w;
}

static inline void set_offset(Record *record, Color *offset)
{
    record->offset.red = offset->red;
    record->offset.green = offset->green;
    record->offset.blue = offset->blue;
    record->offset.alpha = offset->alpha;
}

static inline void set_color(Record *record, Vector *color)
{
    record->color.x = color->x;
    record->color.y = color->y;
    record->color.z = color->z;
    record->color.w = color->w;
}

static inline void hide(Record *record)
{
    if (record != NULL)
        record->flags |= 0x18;
}

void func_00242AC0(s32 side)
{
    Globals *globals = D_00427A04;
    s32 number = func_0021EA20(side);
    Player *player = func_0021EC70(number);
    Slot *slot = func_0021EC40(number);
    s32 form;
    s32 bar_track;
    s32 color_track;
    s32 icon_track;
    PositionSample bar;
    PositionSample icon;
    ColorSample color;

    func_0021EA50(number);
    form = func_0021EA30(number)->number;
    if (form > 1 && (player->kind == 0x2A || player->kind == 0x2B) && !(slot->flags & 0x10000)) {
        s32 source;
        s32 portrait;

        if (player->kind == 0x2A)
            source = (side & 1) + 0x41;
        else
            source = (side & 1) + 0x43;
        portrait = player->portrait + form * 10;
        use_textures(globals->portrait_textures, 0x4000000);
        if (D_00541CE0.gauges[side].portrait != NULL) {
            set_render_record_value(D_00541CE0.gauges[side].portrait, 1, portrait);
            update_render_animation_node(D_00541CE0.gauges[side].portrait);
        } else {
            D_00541CE0.gauges[side].portrait =
                build_render_node_from_source(globals->portraits->nodes[source], portrait);
        }
        func_0021E130(D_00541CE0.gauges[side].portrait, 0x18);
    } else {
        if (D_00541CE0.gauges[side].portrait != NULL)
            collect_render_node_graph(D_00541CE0.gauges[side].portrait, 1);
        D_00541CE0.gauges[side].portrait = NULL;
    }
    use_textures(globals->textures, 0x4010000);
    if (slot->flags & 0x1C000) {
        func_00241850(side);
        hide(D_00541CE0.gauges[side].bar);
        hide(D_00541CE0.gauges[side].icon);
        hide(D_00541CE0.gauges[side].frame);
        return;
    }
    if (slot->flags & 0x80) {
        slot->intro_time += D_00428304;
        if (slot->intro_time > 60.0f) {
            slot->flags ^= 0x80;
            slot->intro_time = 0.0f;
        } else {
            push_render_state_record(NULL);
            build_render_record_from_timeline(globals->source->timelines[side + 0x54],
                                              D_00541CE0.gauges[side].frame, slot->intro_time);
            build_render_record_from_timeline(globals->source->timelines[side], D_00541CE0.gauges[side].bar,
                                              slot->intro_time);
            {
                Record *record = D_00541CE0.gauges[side].icon;

                icon_track = func_0021EC30()->kind == 2 ? side + 0xA2 : side + 0x9E;
                build_render_record_from_timeline(globals->source->timelines[icon_track], record, 0.0f);
            }
            pop_render_state_record();
            return;
        }
    }
    if (slot->flags & 0x800) {
        Source *source;
        Record *record;
        s32 track;

        slot->frame_time += D_00428304;
        push_render_state_record(NULL);
        source = globals->source;
        record = D_00541CE0.gauges[side].frame;
        if (side & 1)
            track = side + 0x58;
        else
            track = side + 0x58;
        build_render_record_from_timeline(source->timelines[track], record, slot->frame_time);
        pop_render_state_record();
    }
    if (slot->flags & 0x1000) {
        slot->flash_time += D_00428304;
        if (slot->flash_time > 10.0f) {
            slot->flash_time = 0.0f;
            slot->flags ^= 0x1000;
        }
        bar_track = (side & 1) + 0x56;
        icon_track = (side & 1) + 0xA0;
    } else {
        bar_track = side;
        icon_track = func_0021EC30()->kind == 2 ? side + 0xA2 : side + 0x9E;
    }
    sample_render_track_c_from_segment_chain(globals->source->timelines[bar_track], &bar, -1,
                                             slot->flash_time);
    sample_render_track_c_from_segment_chain(globals->source->timelines[icon_track], &icon, -1,
                                             slot->flash_time);
    if (player->health < 700) {
        if (slot->flags & 0x100) {
            slot->warning_time += D_00428304;
        } else {
            slot->flags |= 0x100;
            slot->warning_time = 0.0f;
        }
        color_track = side + 0x52;
    } else {
        color_track = side;
    }
    sample_render_track_d_from_segment_chain(globals->source->timelines[color_track], &color, -1,
                                             slot->warning_time);
    set_position(D_00541CE0.gauges[side].bar, &bar.position);
    set_offset(D_00541CE0.gauges[side].bar, &color.offset);
    set_color(D_00541CE0.gauges[side].bar, &color.color);
    set_position(D_00541CE0.gauges[side].icon, &icon.position);
    hide(D_00541CE0.gauges[side].bar);
    hide(D_00541CE0.gauges[side].icon);
    hide(D_00541CE0.gauges[side].frame);
}
