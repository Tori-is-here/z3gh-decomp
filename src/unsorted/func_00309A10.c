#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Record {
    u8 unknown_00[0x18];
    s16 texture;
    u8 unknown_1A[0x26];
    f32 left, top, right, bottom;
} Record;

typedef struct Assets {
    u8 unknown_00[0x1C];
    void **timelines;
} Assets;

typedef struct View {
    u8 unknown_00[0x30];
    f32 x, y;
} View;

typedef struct Map {
    u8 unknown_00[0x30];
    Assets *assets;
    u8 unknown_34[0x10];
    View *view;
} Map;

typedef struct Marker {
    s32 time;
    s8 kind;
    u8 unknown_05[3];
    s16 icon, badge;
    f32 x, y;
} Marker;

extern Vector D_00411CE0;
extern Map *D_00428554;
extern f32 D_0042803C;
extern Record *acquire_render_record_buffer(void *, f32);
extern void apply_render_position_vector(Vector *);
extern void enqueue_render_graph_record(Record *, s32);
extern void load_default_render_state_record(void *);
extern void pop_render_state_record(void);
extern void prepare_and_render_timeline_record(void *, f32);
extern void push_render_state_record(const void *);
extern void render_record_if_active(Record *);

static inline void copy_icon(Record *record, Record *source)
{
    record->texture = source->texture;
    record->left = source->left;
    record->top = source->top;
    record->right = source->right;
    record->bottom = source->bottom;
}

void func_00309A10(Marker *marker)
{
    Vector position = {marker->x, marker->y, 0.0f, 1.0f};
    Assets *assets = D_00428554->assets;
    View *view = D_00428554->view;
    s32 icon, badge;
    s32 i;

    position.x += D_00411CE0.x;
    position.y += D_00411CE0.y;
    position.x -= view->x;
    position.y -= view->y;
    if (position.x < -100.0f || !(position.x <= 1000.0f))
        return;
    push_render_state_record(NULL);
    load_default_render_state_record(NULL);
    apply_render_position_vector(&position);
    icon = marker->icon + 0x41;
    badge = marker->badge + 0x39;
    switch (marker->kind) {
    case 0:
        if (marker->badge >= 0) {
            Record *source;
            Record *record;

            source = acquire_render_record_buffer(assets->timelines[icon], 0.0f);
            for (i = 0; i < 3; i++) {
                record = acquire_render_record_buffer(assets->timelines[196 + i], marker->time * D_0042803C);
                copy_icon(record, source);
                render_record_if_active(record);
                enqueue_render_graph_record(record, 1);
            }
            enqueue_render_graph_record(source, 1);
        } else {
            Record *record;
            Record *source;

            record = acquire_render_record_buffer(assets->timelines[169], marker->time * D_0042803C);
            source = acquire_render_record_buffer(assets->timelines[icon], 0.0f);
            copy_icon(record, source);
            render_record_if_active(record);
            enqueue_render_graph_record(source, 1);
            enqueue_render_graph_record(record, 1);
        }
        break;
    case 3: {
        Record *record;
        Record *source;

        record = acquire_render_record_buffer(assets->timelines[170], 0.5f * (marker->time * D_0042803C));
        source = acquire_render_record_buffer(assets->timelines[icon], 0.0f);
        copy_icon(record, source);
        render_record_if_active(record);
        enqueue_render_graph_record(source, 1);
        enqueue_render_graph_record(record, 1);
        break;
    }
    case 1:
    case 2:
        if (marker->badge >= 0) {
            prepare_and_render_timeline_record(assets->timelines[icon], 0.0f);
            prepare_and_render_timeline_record(assets->timelines[badge], 0.0f);
        } else {
            prepare_and_render_timeline_record(assets->timelines[icon], 0.0f);
        }
        break;
    case 5:
        if (marker->badge >= 0) {
            prepare_and_render_timeline_record(assets->timelines[icon], 0.0f);
            prepare_and_render_timeline_record(assets->timelines[badge], 0.0f);
        } else {
            prepare_and_render_timeline_record(assets->timelines[icon], 0.0f);
        }
        prepare_and_render_timeline_record(assets->timelines[167], 0.0f);
        break;
    }
    pop_render_state_record();
}
