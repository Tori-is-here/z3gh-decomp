#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Speech {
    u8 unknown_00[8];
    void *track;
    u32 resource;
    void *task;
    f32 step;
    void (*finished)(void);
    s32 mouth;
    f32 time;
    s32 track_index;
    s32 track_count;
    void *node;
    f32 delay;
    f32 waited;
    s32 route;
    u8 unknown_3C[0x14];
    s32 state;
} Speech;
typedef struct Request { u8 unknown_00[4]; s16 state; u8 unknown_06[0x4E]; u8 *data; } Request;
typedef struct Scene {
    u8 unknown_000[8];
    Request *request;
    u8 *data;
    void *characters;
    s32 textures;
    u8 unknown_018[0x358];
    void (*update)();
    u8 unknown_374[0x18];
    s32 unknown_38C;
    s32 unknown_390;
    s32 unknown_394;
    u8 unknown_398[0x10];
    s32 unknown_3A8;
    u8 unknown_3AC[8];
    s32 unknown_3B4;
} Scene;
extern Speech *D_00428504;
extern Scene *g_mode_reset_word_00428500;
extern void retire_tcb_record(void *);
extern void collect_render_node_graph(void *, s32);
extern void release_pool_block(void *);
extern void release_file_request(void *, s32);
extern void func_001A7790(void *);
extern void func_002DB610(void *, void *, s32, s32);
extern void func_002DB7C0(s32);
extern void func_002DB530();
extern void func_002E6D60();
static inline void release_speech(void)
{
    Speech *speech = D_00428504;

    if (speech->task != 0) {
        retire_tcb_record(speech->task);
        speech->task = 0;
    }
    if (speech->node) {
        collect_render_node_graph(speech->node, 1);
        speech->node = 0;
    }
    if (D_00428504) {
        release_pool_block(D_00428504);
        D_00428504 = 0;
    }
}
static inline void select_track(s32 track)
{
    Speech *speech = D_00428504;

    if (track >= speech->track_count)
        track = 0;
    speech->track_index = track;
    speech->time = 0;
}
static inline void start_speech(u32 resource, s32 track, f32 delay)
{
    Speech *speech = D_00428504;

    set_task_callback(speech->task, func_002DB530);
    speech->waited = 0;
    D_00428504->time = 0;
    speech->resource = resource;
    speech->delay = delay;
    speech->track_index = track;
    speech->finished = 0;
    speech->state = 0;
}
static inline void load_scene(void)
{
    Scene *scene = g_mode_reset_word_00428500;

    scene->data = scene->request->data;
    func_001A7790(scene->data);
    func_002DB610(scene->data, scene->characters, scene->textures, 0x182);
    scene->request->data = 0;
    release_file_request(scene->request, 0);
    scene->request = 0;
}
static inline void restart_scene(void)
{
    Scene *scene = g_mode_reset_word_00428500;

    scene->unknown_38C = 0;
    scene->unknown_394 = 0;
    scene->unknown_3B4 = 0;
    scene->unknown_3A8 = 0;
    scene->update = func_002E6D60;
}
static inline void say(s32 track)
{
    s32 numbers[37] = {
        4345, 4346, 4347, 4348, 4349, 4350, 4351, 4352, 4353, 4354,
        4355, 4356, 4357, 4358, 4359, 4360, 4361, 4362, 4363, 4364,
        4365, 4366, 4367, 4368, 4369, 4370, 4371, 4372, 4373, 4374,
        4375, 4376, 4377, 4378, -1, -1, -1,
    };

    s32 number = numbers[track];

    if (number != -1) {
        select_track(track);
        start_speech(number | 0x20000, track, 30.0f);
    }
    func_002DB7C0(track);
}
void func_002DC370(void)
{
    Scene *scene = g_mode_reset_word_00428500;

    if (scene->request->state != 3)
        return;
    release_speech();
    if (scene->data) {
        release_pool_block(scene->data);
        scene->data = 0;
    }
    load_scene();
    restart_scene();
    say(0x22);
}
