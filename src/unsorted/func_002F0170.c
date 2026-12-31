#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Node {
    u8 unknown_00[0x5C];
    f32 time;
} Node;

typedef struct Table {
    u8 unknown_000[0x12C];
    void *track;
} Table;

typedef struct Resource {
    u8 unknown_00[0x1C];
    Table *table;
} Resource;

typedef struct Scene {
    Resource *resource;
    u8 unknown_04[4];
    void *actor;
    u8 unknown_0C[0x1C];
    Node *node;
    f32 progress;
    u8 unknown_30[0xA8];
    s32 frame;
    s32 choice;
    u8 unknown_0E0;
    u8 expression;
    u8 unknown_0E2[0x3E];
    f32 remaining;
    s32 voice;
} Scene;

typedef struct Task {
    u8 unknown_00[0x30];
    Scene *scene;
} Task;

extern f32 D_0042803C;
extern f32 D_004960D4[];
extern void func_002EE750(Scene *);
extern void enqueue_render_graph_record(Node *, s32);
extern void sample_render_track_c_from_segment_chain(void *, void *, s32, f32);
extern void func_002C8490(void *, void *);
extern void func_002C84A0(void *, s64);
extern u32 advance_pseudorandom_state(s32);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern void append_render_queue_record(Node *);
extern void func_002EFFA0();

void func_002F0170(Task *task)
{
    Scene *scene = task->scene;
    f32 transform[8];
    s32 choice;

    func_002EE750(scene);
    scene->remaining -= D_0042803C;
    if (scene->remaining < 0.0f) {
        if (scene->node != 0) {
            enqueue_render_graph_record(scene->node, 0);
            scene->node = 0;
        }
        sample_render_track_c_from_segment_chain(scene->resource->table->track, transform, -1, 0.0f);
        func_002C8490(scene->actor, transform);
        choice = advance_pseudorandom_state(32) % 3;
        scene->expression = choice + 17;
        func_002C84A0(scene->actor, scene->expression);
        {
            s32 voices[3] = {4263, 4264, 4265};

            scene->choice = choice;
            scene->frame = 0;
            scene->voice = request_audio_resource_on_route(1, voices[choice] | 0x20000, 0);
        }
        set_audio_route_gain(scene->voice, D_004960D4[0]);
        set_audio_route_state(scene->voice, 1);
        set_task_callback(task, func_002EFFA0);
        return;
    }
    scene->progress = scene->remaining / 50.0f;
    scene->node->time = scene->progress;
    append_render_queue_record(scene->node);
}
