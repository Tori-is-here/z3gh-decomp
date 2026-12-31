#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Record {
    u8 unknown_00[0x20];
    f32 position[4];
} Record;

typedef struct Track {
    u8 unknown_00[0x10];
    void *source;
} Track;

typedef struct Node {
    void *source;
    u8 unknown_04[8];
    s32 kind;
    u8 unknown_10[0x20];
    Record *record;
} Node;

typedef struct Panel {
    f32 origin[4];
    u8 unknown_10[0x20];
    Node *nodes[8];
    Record *records[6];
} Panel;

typedef struct Gauge {
    u8 unknown_00[0x4C];
    u16 changed;
    u16 unknown_4E;
    s16 values[8];
    u8 unknown_60[0x50];
    f32 times[8];
} Gauge;

typedef struct Source {
    u8 unknown_00[0x1C];
    void **timelines;
} Source;

typedef struct Globals {
    u8 unknown_0000[0x10F0];
    u8 *textures;
    u32 unknown_10F4;
    Source *source;
} Globals;

extern Globals *D_00427A04;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void func_0021E570(Node *, void *, s32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
extern void set_render_record_value(Node *, s32, f32);
extern void update_render_animation_node(Node *);
extern void build_render_record_from_timeline(void *, Record *, f32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void *get_track(Node *node)
{
    return node->kind == 2 ? ((Track *)node->source)->source : node->source;
}

static inline void move_node(Panel *panel, Node *node, void *track, f32 time, s32 mode)
{
    sample_render_track_d_from_segment_chain(time, track, panel->unknown_10, mode);
    func_0021E570(node, panel->unknown_10, 3);
}

static inline void draw_mark(Panel *panel, Node *node, Gauge *gauge, Source *source, s32 i, s32 track,
                             s32 timeline, s32 *slots)
{
    move_node(panel, node, source->timelines[track], gauge->times[i], -1);
    build_render_record_from_timeline(source->timelines[timeline], panel->records[slots[i]], gauge->times[i]);
    panel->records[slots[i]]->position[1] = node->record->position[1];
    vu_add(panel->records[slots[i]]->position, panel->records[slots[i]]->position, panel->origin);
}

void func_00243250(s32 side, Panel *panel, Gauge *gauge, s32 is_forced)
{
    Globals *globals = D_00427A04;
    u8 *textures = globals->textures;
    Source *source = globals->source;
    s16 *values = gauge->values;
    s32 masks[8] = {1, 2, 4, 8, 0x30, 0xC0, 0x100, 0x200};
    s32 slots[8] = {0, -1, -1, 1, 2, 3, 4, 5};
    f32 limits[8] = {9999.0f, 9999.0f, 9999.0f, 9999.0f, 299.0f, 299.0f, 9999.0f, 9999.0f};
    Node *node;
    s32 i;
    s32 timeline;

    use_textures(textures, 0x4001000);
    push_render_state_record(0);
    for (i = 0; i < 8; i++) {
        node = panel->nodes[i];
        if (node == NULL)
            continue;
        if (!(gauge->changed & masks[i]) && !is_forced) {
            move_node(panel, node, get_track(node), 0.0f, 0);
        } else {
            f32 value = values[i];
            if (value >= limits[i])
                value = limits[i];
            set_render_record_value(node, 1, value);
            update_render_animation_node(node);
            if ((gauge->changed & masks[i]) && ((u32)slots[i] != 0xFFFFFFFF)) {
                if ((i == 4 && (gauge->changed & 0x20)) || (i == 5 && (gauge->changed & 0x80))) {
                    timeline = side & 1 ? 0x13 : 0x11;
                    draw_mark(panel, node, gauge, source, i, 0x32, timeline, slots);
                } else {
                    timeline = side & 1 ? 0x12 : 0x10;
                    draw_mark(panel, node, gauge, source, i, 0x31, timeline, slots);
                }
            }
        }
    }
    pop_render_state_record();
}
