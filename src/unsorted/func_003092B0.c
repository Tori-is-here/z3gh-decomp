#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Record {
    u8 unknown_00[0x20];
    f32 x, y;
} Record;

typedef struct Scene {
    u8 unknown_00[0x1C];
    void **timelines;
} Scene;

typedef struct Anchor {
    u8 unknown_00[0x30];
    f32 x;
    f32 y;
    f32 scale;
} Anchor;

typedef struct Track {
    u8 unknown_00[8];
    s32 frame;
} Track;

typedef struct Board {
    u8 unknown_000[0x30];
    Scene *scene;
    u8 unknown_034[0x10];
    Anchor *anchor;
    u8 unknown_048[0x94];
    Track track;
} Board;

extern Board *D_00428554;
extern f32 D_0042803C;
extern f32 D_00427DF8;
extern s8 D_00584B92[];
extern void push_render_state_record(const void *);
extern void load_default_render_state_record(void *);
extern Record *acquire_render_record_buffer(void *, f32);
extern void apply_render_position_vector(f32 *);
extern void prepare_and_render_timeline_record(void *, f32);
extern void enqueue_render_graph_record(Record *, s32);
extern void pop_render_state_record(void);

static inline f32 get_height(void)
{
    f32 height = 50.0f + ((D_00584B92[0] + 1) * 100 + 136);

    return height;
}

static inline void get_place(s32 levels, s32 depth, s32 index, f32 *x, f32 *y)
{
    f32 left = ((1 << levels) - 1) * 100 + 400 + levels * 5;
    f32 top = 50.0f + ((levels + 1) * 100 + 136);
    s32 i;

    left /= -2.0f;
    top /= 2.0f;
    if (y)
        *y = top - 64.0f - 50.0f - depth * 100;
    for (i = 1; i <= depth; i++)
        left += 0.5f * (f32)((1 << (i - 1)) * 100);
    if (x)
        *x = 200.0f + left + ((1 << depth) * 100) * (index >> depth);
}

static inline void draw_timeline(Scene *scene, s32 number, f32 frame)
{
    prepare_and_render_timeline_record(scene->timelines[number], frame);
}

static inline f32 get_scale(void)
{
    return D_00428554->anchor->scale;
}

static inline f32 scale_offset(f32 y)
{
    return (y - 100.0f) * (1.0f - get_scale() / 100.0f);
}

void func_003092B0(s32 is_second)
{
    Scene *scene = D_00428554->scene;
    Track *track = &D_00428554->track;
    s32 levels = D_00584B92[0];
    f32 x;
    f32 y;
    f32 offset[4];
    f32 position[4];
    Record *record;
    Anchor *anchor;

    get_place(levels, levels, 0, &x, &y);
    anchor = D_00428554->anchor;
    offset[0] = anchor->x;
    offset[1] = anchor->y;
    offset[2] = 0.0f;
    vu_negate(offset, offset);
    push_render_state_record(0);
    switch (is_second) {
    case 0:
        y = get_height() * scale_offset(y) / D_00427DF8;
        offset[1] += y;
        apply_render_position_vector(offset);
        draw_timeline(scene, 22, track->frame * D_0042803C);
        draw_timeline(scene, 16, track->frame * D_0042803C);
        draw_timeline(scene, 9, track->frame * D_0042803C);
        draw_timeline(scene, 12, track->frame * D_0042803C);
        draw_timeline(scene, 21, track->frame * D_0042803C);
        draw_timeline(scene, 15, track->frame * D_0042803C);
        break;
    case 1:
        y -= 100.0f;
        push_render_state_record(0);
        load_default_render_state_record(0);
        record = acquire_render_record_buffer(scene->timelines[10], 0.0f);
        pop_render_state_record();
        position[0] = x - record->x;
        position[1] = y - record->y;
        position[2] = 0.0f;
        position[3] = 1.0f;
        apply_render_position_vector(offset);
        apply_render_position_vector(position);
        draw_timeline(scene, 18, 0.0f);
        draw_timeline(scene, 24, 0.0f);
        draw_timeline(scene, 10, 0.0f);
        draw_timeline(scene, 13, 0.0f);
        draw_timeline(scene, 17, 0.0f);
        draw_timeline(scene, 23, 0.0f);
        enqueue_render_graph_record(record, 1);
        break;
    }
    pop_render_state_record();
}
