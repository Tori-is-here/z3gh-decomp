#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Timeline {
    u8 unknown_00[0xC];
    void *effect;
} Timeline;

typedef struct Node {
    u8 unknown_00[8];
    struct Node *next;
    s32 unknown_0C;
    void *timeline;
} Node;

typedef struct Graph {
    u8 unknown_00[4];
    Node *first;
} Graph;

typedef struct Assets {
    u8 unknown_00[0x14];
    Graph **sources;
    u8 unknown_18[4];
    Timeline **timelines;
} Assets;

typedef struct Row {
    s32 item;
    s32 unknown_04;
    s32 price;
    s16 kind;
    s16 unknown_0E;
    s32 flags;
} Row;

typedef struct Motion {
    s32 number;
    s32 unknown_04;
    s32 frame;
    s32 is_hidden;
    s16 text;
    u8 unknown_12[0x1E];
} Motion;

typedef struct Menu {
    u8 unknown_000[0x24];
    void *label;
    Assets *assets;
    u8 *digits;
    u8 unknown_030[0x20];
    s32 is_selling;
    u8 unknown_054[0xC];
    s32 tab;
    s32 unknown_064;
    s32 cursor;
    u8 unknown_06C[8];
    s32 percent;
    u8 unknown_078[0x148];
    Row *rows[4];
    u8 unknown_1D0[4];
    Motion motions[11];
} Menu;

void func_00277ED0(void);
void func_00278420(Row *, s32);
void func_002C8490(u32, s32);
void func_002C84A0(void *, s64);
s32 acquire_render_record_buffer(s32, f32);
void apply_render_effect(void *, s32, s32, s32, f32);
void apply_render_position_vector(const void *);
void build_and_dispatch_render_records_from_source_graph(void *, s32, f32);
void enqueue_render_graph_record(s32, s32);
void load_default_render_state_record(void *);
void pop_render_state_record(void);
void prepare_and_render_timeline_record(void *, f32);
void push_render_state_record(const void *);
u32 query_render_animation_mask(void *, f32);
void queue_zbuf_register_update(s32, s32);
void render_record_if_active(void *);
void func_0022DE30(void *, void *, s32, f32);
void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
void set_resource_translation_context(u8 *, s32);

typedef struct {
    s32 ids[5];
} TabNumbers;

typedef union {
    Vector vector;
    s128 aligned_quad;
} Position;

typedef struct {
    Position first, second;
} Sample;

typedef union {
    TabNumbers rows;
    Position alignment;
} Tabs;

typedef struct Base0 {
    u8 unknown_00[16];
    TabNumbers value;
} Base0;

extern const Base0 D_0040C0B0;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_004283A8;

typedef struct {
    f32 x, y, z, alpha;
} Scale;

#define TIMELINES(type, assets) ((type *)(*((u8 **)(assets + 0x1C))))
#define SOURCES(assets) ((void **)(*((u8 **)(assets + 0x14))))
#define TIMELINE(assets, number) *((void **)((*((u8 **)(assets + 0x1C))) + (number) * 4))
#define TIMELINE_ID(assets, number) *((const s32 *)((*((u8 **)(assets + 0x1C))) + (number) * 4))
#define EFFECT(assets, number) *((void **)((*((u8 **)((*((u8 **)(assets + 0x1C))) + (number) * 4))) + 0xC))
#define MENU ((Menu *)D_004283A8)

static inline void draw_plain(s32 timeline)
{
    u8 *record = (u8 *)(u32)acquire_render_record_buffer(timeline, 0.0f);
    Scale *scale = (Scale *)(record + 0x50);
    f32 alpha = scale->alpha;
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
    scale->alpha = alpha;
    render_record_if_active(record);
    enqueue_render_graph_record((s32)(u32)record, 1);
}

/* Draws the shop menu: tabs, rows, the cursor, the message box and the progress gauge. */
void func_00278AC0(void)
{
    Sample text_position;
    Sample parent;
    Tabs tabs;
    Sample entry;
    Position offset;
    f32 scale;
    s32 digits;
    s32 value;
    s8 is_locked;
    s32 back;
    s32 gauge;
    s32 is_selling;
    s32 text;
    s32 number;
    s32 row_offset;
    s32 frame;
    Motion *first;
    Motion *second;
    Motion *left;
    Motion *right;
    u8 *window;
    u8 *message;
    f32 first_frame;
    u8 *record;
    u8 *anchor;
    u8 *bar;
    u8 *row;
    f32 alpha;
    u8 *assets;
    u8 *node;
    func_00277ED0();
    digits = *((s32 *)(D_004283A8 + 0x2C));
    D_004282F8 = digits;
    D_00428300 = 0x11401200;
    D_004282FC = 0;
    set_resource_translation_context((u8 *)digits, 0x11401200);
    g_mode_render_context_reset_word_00427EB8 = 0;
    queue_zbuf_register_update(0, 1);
    assets = *((u8 **)(D_004283A8 + 0x28));
    push_render_state_record(0);
    load_default_render_state_record(0);
    build_and_dispatch_render_records_from_source_graph(SOURCES(assets)[MENU->motions[0].number], 1,
                                                        ((MENU->motions[0].frame)) * D_0042803C);
    first_frame = (MENU->motions[1].frame);
    first = &MENU->motions[1];
    prepare_and_render_timeline_record(TIMELINES(void *, assets)[first->number], first_frame * D_0042803C);
    value = ((u32)TIMELINES(void *, assets)[first->number]);
    {
        u32 mask = query_render_animation_mask((void *)value, first->frame * D_0042803C);
        if (mask == 0xFF) {
            sample_render_track_c_from_segment_chain(0.0f, ((Assets *)assets)->timelines[81], &text_position,
                                                     0);
            func_002C8490(*((const u32 *)(D_004283A8 + 0x24)), (s32)&text_position);
            func_002C84A0(MENU->label, first->text);
        } else {
            func_002C84A0(MENU->label, (-1));
        }
    }
    second = &MENU->motions[2];
    prepare_and_render_timeline_record(TIMELINES(void *, assets)[second->number], second->frame * D_0042803C);
    push_render_state_record(0);
    func_0022DE30(EFFECT(assets, 23), &parent, 0, 0.0f);
    parent.first.vector.x = -parent.first.vector.x;
    parent.first.vector.y = -parent.first.vector.y;
    parent.first.vector.z = 0.0f;
    apply_render_position_vector(&parent.first.vector);
    apply_render_effect(*((void **)(TIMELINES(u8 *, assets)[second->number] + 0xC)), 0, 0, 0,
                        ((second->frame)) * D_0042803C);
    if (MENU->tab == 0) {
        node = *((u8 **)((*((u8 **)((*((u8 **)(assets + 0x14))) + 0xC))) + 4));
        if (node != NULL) {
            do {
                {
                    Scale *scale;
                    record = (u8 *)((u32)acquire_render_record_buffer(*((const s32 *)(node + 0x10)), 0.0f));
                    scale = (Scale *)(record + 0x50);
                    alpha = scale->alpha;
                    scale->x = 1.0f;
                    scale->y = 1.0f;
                    scale->z = 1.0f;
                    scale->alpha = alpha;
                    render_record_if_active(record);
                    enqueue_render_graph_record((s32)record, 1);
                }
                node = *((u8 **)(node + 8));
            } while (node != NULL);
        }
    } else {
        build_and_dispatch_render_records_from_source_graph(((Assets *)assets)->sources[3], 1, 0.0f);
    }
    if (MENU->tab == 1) {
        draw_plain(TIMELINE_ID(assets, 8));
    } else {
        prepare_and_render_timeline_record(((Assets *)assets)->timelines[8], 0.0f);
    }
    if (MENU->tab == 2) {
        draw_plain(TIMELINE_ID(assets, 9));
    } else {
        prepare_and_render_timeline_record(((Assets *)assets)->timelines[9], 0.0f);
    }
    if (MENU->tab == 3) {
        draw_plain(TIMELINE_ID(assets, 10));
    } else {
        prepare_and_render_timeline_record(((Assets *)assets)->timelines[10], 0.0f);
    }
    if (MENU->tab == 4) {
        draw_plain(TIMELINE_ID(assets, 11));
    } else {
        prepare_and_render_timeline_record(((Assets *)assets)->timelines[11], 0.0f);
    }
    prepare_and_render_timeline_record(TIMELINE(assets, 21), MENU->tab);
    tabs.rows = D_0040C0B0.value;
    prepare_and_render_timeline_record(TIMELINES(void *, assets)[tabs.rows.ids[MENU->tab]], 0.0f);
    left = &MENU->motions[3];
    if (left->is_hidden == 0) {
        prepare_and_render_timeline_record(((Assets *)assets)->timelines[left->number],
                                           left->frame * D_0042803C);
    }
    right = &MENU->motions[4];
    if (right->is_hidden == 0) {
        prepare_and_render_timeline_record(((Assets *)assets)->timelines[right->number],
                                           right->frame * D_0042803C);
    }
    push_render_state_record(0);
    row = ((u8 *)(s32)(((u8 **)(D_004283A8 + 0x1C0))[MENU->cursor]));
    is_locked = 0;
    if (row != NULL) {
        if ((*((s32 *)(row + 0x10))) & 1) {
            is_locked = 1;
        }
        if ((*((s32 *)(row + 8))) < 0) {
            is_locked = 1;
        }
    }
    apply_render_effect(EFFECT(assets, 30), 0, 0, 0, is_locked);
    prepare_and_render_timeline_record(((Assets *)assets)->timelines[29], MENU->cursor);
    pop_render_state_record();
    number = 1;
    row_offset = 4;
next_row:
    if ((*((s32 *)((D_004283A8 + row_offset) + 0x1BC))) != 0) {
        func_0022DE30(EFFECT(assets, 29), &entry, 0, 0.0f);
        entry.first.vector.x = -entry.first.vector.x;
        entry.first.vector.y = -entry.first.vector.y;
        entry.first.vector.z = 0.0f;
        push_render_state_record(0);
        apply_render_position_vector(&entry.first.vector);
        apply_render_effect(EFFECT(assets, 29), 0, 0, 0, (number - 1));
        func_00278420(*((Row **)((D_004283A8 + row_offset) + 0x1BC)), (number - 1) == MENU->cursor);
        pop_render_state_record();
        ++number;
        row_offset += 4;
        if (number < 5) {
            goto next_row;
        }
    }
    pop_render_state_record();
    message = D_004283A8 + 0x3B4;
    if (((Motion *)message)->number != 0) {
        is_selling = MENU->is_selling;
        if (is_selling == 0) {
            back = 0x40;
            gauge = 0x44;
            text = 0x42;
            frame = 0x47;
        } else {
            back = 0x40;
            gauge = 0x4B;
            text = 0x49;
            frame = 0x4D;
        }
    } else {
        is_selling = MENU->is_selling;
        if (is_selling == 0) {
            back = 0x3F;
            gauge = 0x43;
            text = 0x41;
            frame = 0x45;
        } else {
            back = 0x3F;
            gauge = 0x4A;
            text = 0x48;
            frame = 0x4C;
        }
    }
    value = MENU->percent;
    {
        u8 *timelines = *((u8 **)(assets + 0x1C));
        scale = value / 100.0f;
        anchor = (u8 *)((u32)acquire_render_record_buffer(*((const s32 *)(timelines + 0x11C)), 0.0f));
    }
    offset.vector.x = -(*((const f32 *)(anchor + 0x20)));
    offset.vector.y = -(*((const f32 *)(anchor + 0x24)));
    offset.vector.w = 1.0f;
    offset.vector.z = 0.0f;
    enqueue_render_graph_record((s32)anchor, 1);
    window = (u8 *)((u32)acquire_render_record_buffer(((u32)TIMELINES(s32, assets)[frame]),
                                                      ((Motion *)message)->frame * D_0042803C));
    render_record_if_active(window);
    prepare_and_render_timeline_record(TIMELINES(void *, assets)[back],
                                       ((*((const s32 *)(message + 8)))) * D_0042803C);
    bar = (u8 *)((u32)acquire_render_record_buffer(((u32)TIMELINES(s32, assets)[gauge]),
                                                   ((*((const s32 *)(message + 8)))) * D_0042803C));
    *((f32 *)(bar + 0x38)) = ((*((f32 *)(bar + 0x38))) * scale);
    *((f32 *)(bar + 0x48)) = ((*((f32 *)(bar + 0x48))) * scale);
    render_record_if_active(bar);
    enqueue_render_graph_record((s32)bar, 1);
    prepare_and_render_timeline_record((void *)((u32)TIMELINES(s32, assets)[text]),
                                       ((*((const s32 *)(message + 8)))) * D_0042803C);
    push_render_state_record(0);
    apply_render_position_vector(&offset.vector);
    apply_render_position_vector(window + 0x20);
    enqueue_render_graph_record((s32)window, 1);
    build_and_dispatch_render_records_from_source_graph(((Assets *)assets)->sources[9], 1, value);
    pop_render_state_record();
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
}
