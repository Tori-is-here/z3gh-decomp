#include "m2c_prelude.h"

typedef struct Record {
    u8 unknown_00[0x18];
    s16 texture;
    u8 unknown_1A[0xA];
    f32 y;
    u8 unknown_28[0x18];
    f32 left, top, right, bottom;
} Record;

typedef struct Resources {
    u8 unknown_00[0x1C];
    void **timelines;
} Resources;

typedef struct Entry {
    s32 capsule;
    s32 unknown_04;
} Entry;

typedef struct Owner {
    u8 unknown_00[0x34];
    s32 is_moving;
} Owner;

typedef struct Menu {
    u8 unknown_000[0x18];
    Owner *owner;
    s32 unknown_01C;
    Resources *resources;
    u8 unknown_024[0x24];
    s32 cursor;
    s32 top;
    s32 selected;
    s32 unknown_054;
    s32 total;
    u8 unknown_05C[0xD8];
    s16 capsules[692];
    s32 slots[48];
    Entry entries[11];
} Menu;

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Color {
    f32 red, green, blue, alpha;
    u8 unknown_10, unknown_11, unknown_12, unknown_13;
    s32 unknown_14;
    f32 unknown_18, unknown_1C;
} Color;

extern Menu *D_0042839C;
extern f32 D_00427C28;
extern s8 D_00422A90[];
extern Record *acquire_render_record_buffer(void *, f32);
extern void apply_render_color_record(Color *);
extern void apply_render_position_vector(Vector *);
extern void enqueue_render_graph_record(Record *, s32);
extern void load_default_render_state_record(void *);
extern void pop_render_state_record(void);
extern void push_render_state_record(const void *);
extern void render_record_if_active(Record *);

static inline s32 get_capsule(s32 slot)
{
    s32 number = D_0042839C->slots[slot];

    if (number < 0)
        return -1;
    if (number >= D_0042839C->total)
        return -1;
    return D_0042839C->capsules[number];
}

static inline void copy_icon(Record *record, Record *source)
{
    record->texture = source->texture;
    record->left = source->left;
    record->top = source->top;
    record->right = source->right;
    record->bottom = source->bottom;
}

void func_00274A50(void)
{
    Resources *resources = D_0042839C->resources;
    Record *frame;
    Record *panel;
    Record *other_frame;
    Record *other_panel;
    s32 j;
    Entry *entry;
    s32 i;
    s32 kind;
    Record *icon;
    Record *moving;
    Vector position = {0.0f, 0.0f, 0.0f, 1.0f};

    position.y = -D_00427C28;
    push_render_state_record(NULL);
    apply_render_position_vector(&position);
    position.y = D_00427C28;
    frame = NULL;
    panel = NULL;
    for (i = 0; i < 11; i++) {
        if (i == 0 && D_0042839C->top == 0) {
            apply_render_position_vector(&position);
            continue;
        }
        entry = &D_0042839C->entries[i];
        if (entry->capsule < 0)
            continue;
        for (j = 0; j < 48; j++) {
            if (entry->capsule == get_capsule(j)) {
                push_render_state_record(NULL);
                kind = D_00422A90[j];
                if (kind < 0) {
                    pop_render_state_record();
                    continue;
                }
                if (j != D_0042839C->selected) {
                    Color color = {0.5f, 0.5f, 0.5f, 1.0f};

                    apply_render_color_record(&color);
                    icon = acquire_render_record_buffer(resources->timelines[kind], 0.0f);
                    other_frame = acquire_render_record_buffer(resources->timelines[56], 0.0f);
                    other_panel = acquire_render_record_buffer(resources->timelines[17], 0.0f);
                    copy_icon(other_panel, icon);
                    enqueue_render_graph_record(icon, 1);
                    render_record_if_active(other_frame);
                    render_record_if_active(other_panel);
                    enqueue_render_graph_record(other_frame, 1);
                    enqueue_render_graph_record(other_panel, 1);
                } else {
                    icon = acquire_render_record_buffer(resources->timelines[kind], 0.0f);
                    if (D_0042839C->owner->is_moving != 0) {
                        push_render_state_record(NULL);
                        load_default_render_state_record(NULL);
                        panel = acquire_render_record_buffer(resources->timelines[16], 0.0f);
                        moving = acquire_render_record_buffer(resources->timelines[55], 0.0f);
                        frame = moving;
                        copy_icon(panel, icon);
                        frame->y += D_00427C28 * D_0042839C->cursor;
                        panel->y += D_00427C28 * D_0042839C->cursor;
                        pop_render_state_record();
                    } else {
                        panel = acquire_render_record_buffer(resources->timelines[16], 0.0f);
                        frame = acquire_render_record_buffer(resources->timelines[55], 0.0f);
                        panel->texture = icon->texture;
                        panel->left = icon->left;
                        panel->top = icon->top;
                        panel->right = icon->right;
                        panel->bottom = icon->bottom;
                    }
                    enqueue_render_graph_record(icon, 1);
                }
                pop_render_state_record();
            }
        }
        apply_render_position_vector(&position);
    }
    if (frame != NULL && panel != NULL) {
        render_record_if_active(frame);
        render_record_if_active(panel);
        enqueue_render_graph_record(frame, 1);
        enqueue_render_graph_record(panel, 1);
    }
    pop_render_state_record();
}
