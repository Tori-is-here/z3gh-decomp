#include "m2c_prelude.h"

typedef struct FileRequest {
    s32 unknown_00;
    s16 state;
    u8 unknown_06[0x4E];
    u8 *data;
} FileRequest;
typedef struct Shared {
    FileRequest *requests[3];
} Shared;
typedef struct Screen {
    u8 *files[2];
    u8 unknown_08[0x2C];
    u8 *picture;
    u8 unknown_38[0x14];
    s8 is_ready;
    u8 unknown_4D[3];
    f32 delay;
    s32 unknown_54;
    s8 unknown_58;
} Screen;
typedef struct Wait {
    Screen *screen;
    s32 frames;
} Wait;
typedef struct Task {
    u8 unknown_00[0x1C];
    void (*callback)(struct Task *);
    u8 unknown_20[0x10];
    Wait wait;
} Task;
extern Shared *g_scene_effect_shared_record_004284F8;
extern f32 D_004960CC[];
extern s16 D_004960B4[];
extern void cleanup_audio_routes(s32);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void set_audio_route_gain(s32, f32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_state(s32, s32);
extern void release_file_request(FileRequest *, s32);
extern void relocate_resource_graph(u8 *);
extern s32 dispatch_registered_resource_format(u8 *);
extern void func_001A7790(u8 *);
extern void set_render_runtime_word_00231E00(s32);
extern void func_002D9470(Screen *);
extern void func_002D9B70(Task *);

void tick_scene_effect_resource_wait_context(Task *task)
{
    Screen *screen = task->wait.screen;
    Shared *shared = g_scene_effect_shared_record_004284F8;
    Wait *wait = &task->wait;

    if (wait->frames != 0) {
        if (wait->frames == 10)
            cleanup_audio_routes(-1);
        wait->frames--;
        return;
    }
    if (shared->requests[1]->state != 3)
        return;
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    set_audio_route_gain(0, D_004960CC[0]);
    request_audio_resource_on_route(0, 0x210B0, 0);
    set_audio_route_state(0, 0);
    screen->files[0] = shared->requests[0]->data;
    shared->requests[0]->data = 0;
    release_file_request(shared->requests[0], 0);
    screen->files[1] = shared->requests[1]->data;
    shared->requests[1]->data = 0;
    release_file_request(shared->requests[1], 0);
    relocate_resource_graph(screen->files[0]);
    dispatch_registered_resource_format(screen->files[1]);
    screen->picture = shared->requests[2]->data;
    shared->requests[2]->data = 0;
    release_file_request(shared->requests[2], 0);
    shared->requests[2] = 0;
    func_001A7790(screen->picture);
    if (D_004960B4[0] != 0)
        set_render_runtime_word_00231E00(1);
    else
        set_render_runtime_word_00231E00(0);
    func_002D9470(screen);
    screen->delay = 35.0f;
    screen->is_ready = 1;
    screen->unknown_58 = 0;
    task->callback = func_002D9B70 == 0 ? 0 : func_002D9B70;
}
