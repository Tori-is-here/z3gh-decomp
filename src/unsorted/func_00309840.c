#include "m2c_prelude.h"

typedef struct Color {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Color;
typedef struct Record {
    u8 unknown_00[0x18];
    s16 texture;
    u8 unknown_1A[0x26];
    Color color;
} Record;
typedef struct Scene {
    u8 unknown_00[0x1C];
    s32 *sources;
} Scene;
typedef struct Clock {
    u8 unknown_00[8];
    s32 frame;
} Clock;
extern u8 *D_00428554;
extern s8 D_00584B94[];
extern s8 D_0046A5CA[];
extern f32 D_0042803C;
extern f32 D_00411E60[];
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(f32 *);
extern Record *acquire_render_record_buffer(s32, f32);
extern void render_record_if_active(Record *);
extern void enqueue_render_graph_record(Record *, s32);
void func_00309840(void)
{
    Scene *scene;
    Record *frame;
    Record *name;
    Record *picture;
    Record *name_source;
    Record *picture_source;
    Clock *clock = (Clock *)(D_00428554 + 0x10C);
    f32 time;
    s32 number = D_00584B94[0];
    scene = *(Scene **)(D_00428554 + 0x30);
    push_render_state_record(0);
    apply_render_position_vector(D_00411E60);
    time = number == 0 ? clock->frame * D_0042803C : 1000.0f;
    frame = acquire_render_record_buffer(scene->sources[6], time);
    name = acquire_render_record_buffer(scene->sources[33], clock->frame * D_0042803C);
    picture = acquire_render_record_buffer(scene->sources[27], time);
    name_source = acquire_render_record_buffer(scene->sources[number + 35], clock->frame * D_0042803C);
    number = 29;
    picture_source = acquire_render_record_buffer(scene->sources[D_0046A5CA[0] + number], time);
    name->texture = name_source->texture;
    name->color.x = name_source->color.x;
    name->color.y = name_source->color.y;
    name->color.z = name_source->color.z;
    name->color.w = name_source->color.w;
    picture->texture = picture_source->texture;
    picture->color.x = picture_source->color.x;
    picture->color.y = picture_source->color.y;
    picture->color.z = picture_source->color.z;
    picture->color.w = picture_source->color.w;
    render_record_if_active(frame);
    render_record_if_active(name);
    render_record_if_active(picture);
    enqueue_render_graph_record(frame, 1);
    enqueue_render_graph_record(name, 1);
    enqueue_render_graph_record(picture, 1);
    enqueue_render_graph_record(name_source, 1);
    enqueue_render_graph_record(picture_source, 1);
    pop_render_state_record();
}
