#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Task Task;

typedef struct Request {
    s32 unknown_00;
    s16 state;
    u8 unknown_06[0x4E];
    void *data;
} Request;

typedef struct Scene {
    Request *model_request;
    Request *texture_request;
    Request *extra_request;
    void *extra;
    void *model;
    void *textures;
    u8 unknown_018[0x334];
    Task *task;
    u8 unknown_350[0x18];
    void *left;
    void *right;
    u8 unknown_370[0x60];
    f32 time;
    u8 unknown_3D4[0x70];
    s32 frames;
} Scene;

extern Scene *g_mode_reset_word_00428500;
extern f32 D_004960CC[];
extern char D_00426C90[];
extern s32 func_002C84B0(void *);
extern void relocate_resource_graph(void *);
extern void release_file_request(Request *, s32);
extern void begin_fade_decrement(s32, s32);
extern void func_002E7640(void);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern void func_001A7790(void *);
extern void func_002DB610(void *, void *, void *, s32);
extern Task *register_tcb(void (*)(Task *), s32, s32, s32, s32, char *);
extern void func_002E7220(Task *);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern void func_002E9070(Task *);

static inline s32 is_loaded(Scene *scene)
{
    if (scene->model_request->state != 3)
        return 0;
    if (scene->texture_request->state != 3)
        return 0;
    return 1;
}

static inline void take_resources(Scene *scene)
{
    scene->model = scene->model_request->data;
    scene->textures = scene->texture_request->data;
    relocate_resource_graph(scene->model);
    scene->model_request->data = 0;
    scene->texture_request->data = 0;
    release_file_request(scene->model_request, 0);
    release_file_request(scene->texture_request, 0);
    scene->model_request = 0;
    scene->texture_request = 0;
}

static inline void take_extra(void)
{
    Scene *scene = g_mode_reset_word_00428500;

    scene->extra = scene->extra_request->data;
    func_001A7790(scene->extra);
    func_002DB610(scene->extra, scene->model, scene->textures, 0x182);
    scene->extra_request->data = 0;
    release_file_request(scene->extra_request, 0);
    scene->extra_request = 0;
}

void func_002E90E0(Task *task)
{
    Scene *scene = g_mode_reset_word_00428500;

    if (is_loaded(scene) != 1 || scene->frames == 0) {
        scene->frames++;
        return;
    } else {
        if ((s16)func_002C84B0(scene->left) == 1)
            return;
        if ((s16)func_002C84B0(scene->right) == 1)
            return;
        {
            Scene *current = g_mode_reset_word_00428500;

            if (current->extra_request->state == 3) {
                take_resources(current);
                begin_fade_decrement(-1, 0);
                func_002E7640();
                scene->time = 0.0f;
                set_audio_route_gain(0, D_004960CC[0]);
                set_audio_route_state(0, 0);
                take_extra();
                scene->task = register_tcb(func_002E7220, 0, 0xC100, 0x4000, 2, D_00426C90);
                request_audio_resource_on_route(0, 0x210B2, 0);
                set_task_callback(task, func_002E9070);
                return;
            }
        }
    }
}
