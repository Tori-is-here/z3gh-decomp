#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Request {
    u8 unknown_00[4];
    s16 state;
    u8 unknown_06[0x4E];
    void *data;
} Request;

typedef struct Source {
    u8 unknown_00[0x14];
    void **nodes;
} Source;

typedef struct Scene {
    Source *source;
    u8 *textures;
    void *children[2];
    u8 unknown_10[4];
    void *node;
    f32 time;
} Scene;

typedef struct Loader {
    Request *first, *second;
    u8 unknown_08[4];
    void *start_task, *end_task;
} Loader;

typedef struct Child {
    s32 chooser;
    void *computer;
    Scene *scene;
    s8 unknown_0C;
    u8 side;
    s8 unknown_0E;
    u8 sound, number, kind, group;
} Child;

typedef struct Payload {
    Scene *scene;
    s32 delay;
} Payload;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Payload payload;
} Task;

extern Loader *D_0042856C;
extern u8 D_00578811[], D_0046A5CC[];
extern s16 D_00578812[], D_00578816[], D_0057881A[], D_004960B4[];
extern char D_00427588[], D_00427598[], D_004275B0[];
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void cleanup_audio_routes(s32);
extern s32 func_0031C630(void);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void initialize_scene_audio_route_zero(void);
extern void release_file_request(Request *, s32);
extern void relocate_resource_graph(void *);
extern s32 dispatch_registered_resource_format(void *);
extern void func_00294360(void);
extern s32 func_002943F0(s32, s32, s32, s32, s32, s32, s32, s32, u64);
extern void *register_tcb(void *, void *, s32, s32, s32, char *);
extern void *memset(void *, s32, s32);
extern void set_render_runtime_word_00231E00(s32);
extern void func_002828A0(s32);
extern s32 func_00283360(s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *func_00319140(u8, u8, u8);
extern void *build_render_node_from_source(void *, f32);
extern void func_00314430();
extern void func_003143E0();
extern void func_00314990();
extern void func_003146C0();
extern void func_00315080();

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void *create_child(void *data, s32 side, s32 sound, s32 number, s32 group)
{
    Scene *scene = data;
    Child *child;
    Task *task = register_tcb(NULL, NULL, 0x2100, 8, 2, D_004275B0);
    child = (Child *)&task->payload;
    scene->children[side] = task;
    memset(child, 0, sizeof(Child));
    child->side = side;
    if (D_00578812[side] == 0) {
        child->chooser = func_00283360(5, sound, number, -1, *(u8 *)&D_00578816[child->side],
                                       *(u8 *)&D_0057881A[child->side], 0, 3);
        child->computer = NULL;
        set_task_callback(task, func_00314990);
    } else {
        child->chooser = 0;
        child->computer = func_00319140(group, side, side);
        set_task_callback(task, func_003146C0);
    }
    child->scene = scene;
    child->sound = sound;
    child->number = number;
    child->kind = side;
    child->group = group;
    return task;
}

void func_00315180(Task *task)
{
    Payload *payload = &task->payload;
    Loader *loader = D_0042856C;
    Scene *scene = task->payload.scene;
    if (payload->delay != 0) {
        if (payload->delay == 10 && D_00578811[0] != 0)
            cleanup_audio_routes(-1);
        payload->delay--;
        return;
    }
    if (loader->second->state != 3)
        return;
    if (func_0031C630() != 1)
        return;
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    if (D_00578811[0] != 0)
        initialize_scene_audio_route_zero();
    D_00578811[0] = 1;
    scene->source = loader->first->data;
    loader->first->data = NULL;
    release_file_request(loader->first, 0);
    loader->first = NULL;
    scene->textures = loader->second->data;
    loader->second->data = NULL;
    release_file_request(loader->second, 0);
    loader->second = NULL;
    relocate_resource_graph(scene->source);
    dispatch_registered_resource_format(scene->textures);
    func_00294360();
    func_002943F0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
    loader->start_task = register_tcb(func_00314430, 0, 0x1001, 8, 2, D_00427588);
    loader->end_task = register_tcb(func_003143E0, 0, 0x3000, 8, 2, D_00427598);
    memset(&((Task *)loader->end_task)->payload, 0, 0x10);
    if (D_004960B4[0] != 0)
        set_render_runtime_word_00231E00(1);
    else
        set_render_runtime_word_00231E00(0);
    D_0046A5CC[0] = 0;
    func_002828A0(0);
    create_child(scene, 0, 0x82, 1, 1);
    create_child(scene, 1, 0x85, 2, 4);
    use_textures(scene->textures, 0x2000);
    scene->node = build_render_node_from_source(scene->source->nodes[1], 0.0f);
    scene->time = 20.0f;
    set_task_callback(task, func_00315080);
}
