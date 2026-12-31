#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct {
    u8 unknown_00[6];
    u8 flags;
} DialogState;

typedef struct Dialog {
    u8 unknown_00[0x30];
    DialogState *state;
} Dialog;

typedef struct Header {
    s32 unknown_00;
    void *root;
} Header;

typedef struct Source {
    u8 unknown_00[0x14];
    Header *header;
} Source;

typedef struct Work {
    Source *source;
    u8 *textures;
    Dialog *dialogs[2];
    void *panels[2];
    u8 unknown_18;
    u8 is_panel[2];
    u8 unknown_1B;
    void *node;
    f32 opacity;
    f32 remaining;
} Work;

typedef struct TaskData {
    Work *work;
    s32 delay;
} TaskData;

typedef struct Task {
    u8 unknown_00[0x30];
    TaskData data;
} Task;

typedef struct File {
    u8 unknown_00[4];
    s16 state;
    u8 unknown_06[0x4E];
    void *data;
} File;

typedef struct Tcb {
    u8 unknown_00[0x30];
    u8 work[0x10];
} Tcb;

typedef struct Scene {
    File *source;
    File *textures;
    void *task;
    s32 unknown_0C;
    Tcb *fade;
} Scene;

extern Scene *D_00428570;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern u8 D_00578811[], D_0046A5CC[];
extern s16 D_004960B4[], D_00578812[], D_00578814[], D_00578816[], D_00578818[], D_0057881A[], D_0057881C[],
    D_00578828[];
extern char D_00427600[], D_00427620[];
extern void set_resource_translation_context(u8 *, s32);
extern void cleanup_audio_routes(s32);
extern s32 func_0031C630(void);
extern void begin_fade_decrement_with_callbacks(s32, void *, void *);
extern void initialize_scene_audio_route_zero(void);
extern void release_file_request(File *, s32);
extern void relocate_resource_graph(void *);
extern s32 dispatch_registered_resource_format(u8 *);
extern void func_00294360(void);
extern s32 func_002943F0(s32, s32, s32, s32, s32, s32, s32, s32, s64);
extern void *register_tcb(void *, s32, s32, s32, s32, char *);
extern void *memset(void *, s32, u32);
extern void set_render_runtime_word_00231E00(s32);
extern void func_002828A0(s32);
extern Dialog *func_00283360(u8, u8, u8, s32, u8, u8, u8, u8);
extern void *func_00319140(u8, u8, u8);
extern void func_00318E20(void *, s16);
extern void *build_render_node_from_source(void *, f32);
extern void func_00282B00(void *, s8);
extern void func_00282A60(void *, f32, f32);
extern void func_00318E40(void *, s16);
extern void func_00315A30(void);
extern void func_003159E0(void);
extern void func_00315D40(void);
extern void func_003165E0(void);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

void func_003166C0(Task *task)
{
    TaskData *data = &task->data;
    Scene *scene = D_00428570;
    Work *work = data->work;
    DialogState *state;

    if (data->delay != 0) {
        if (data->delay == 10 && D_00578811[0] != 0)
            cleanup_audio_routes(-1);
        data->delay--;
        return;
    }
    if (scene->textures->state != 3)
        return;
    if (func_0031C630() != 1)
        return;
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    if (D_00578811[0] != 0)
        initialize_scene_audio_route_zero();
    D_00578811[0] = 1;
    work->source = scene->source->data;
    scene->source->data = 0;
    release_file_request(scene->source, 0);
    scene->source = 0;
    work->textures = scene->textures->data;
    scene->textures->data = 0;
    release_file_request(scene->textures, 0);
    scene->textures = 0;
    relocate_resource_graph(work->source);
    dispatch_registered_resource_format(work->textures);
    func_00294360();
    func_002943F0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
    scene->task = register_tcb(func_00315A30, 0, 0x1001, 8, 2, D_00427600);
    scene->fade = register_tcb(func_003159E0, 0, 0x3000, 8, 2, D_00427620);
    memset(scene->fade->work, 0, 0x10);
    if (D_004960B4[0] != 0)
        set_render_runtime_word_00231E00(1);
    else
        set_render_runtime_word_00231E00(0);
    D_0046A5CC[0] = 3;
    func_002828A0(0);
    work->is_panel[0] = D_00578812[0];
    if (work->is_panel[0] == 0) {
        work->dialogs[0] = func_00283360(5, 0x86, 0, -1, D_00578816[0], D_0057881A[0], 0, 3);
        work->panels[0] = 0;
    } else {
        work->dialogs[0] = 0;
        work->panels[0] = func_00319140(5, 0, 0xFF);
    }
    work->is_panel[1] = D_00578814[0];
    if (work->is_panel[1] == 0) {
        work->dialogs[1] = func_00283360(5, 0x8F, 0, -1, D_00578818[0], D_0057881C[0], 0, 3);
        work->panels[1] = 0;
    } else {
        work->dialogs[1] = 0;
        work->panels[1] = func_00319140(5, 1, 0xFF);
        func_00318E20(work->panels[1], 0);
    }
    use_textures(work->textures, 0x2000);
    work->node = build_render_node_from_source(work->source->header->root, 0.0f);
    if (D_00578828[0] != 0) {
        D_00578828[0] = 0;
        if (work->is_panel[0] != 0) {
            func_00318E20(work->panels[0], 1);
        } else {
            work->dialogs[0]->state->flags |= 8;
            func_00282A60(work->dialogs[0], 0.5f, 1.0f);
        }
        if (work->is_panel[1] == 0) {
            state = work->dialogs[1]->state;
            if (state->flags & 8) {
                state->flags &= ~8;
                func_00282B00(work->dialogs[1], 4);
            }
        } else {
            func_00318E40(work->panels[1], 4);
            func_00318E20(work->panels[1], -1);
        }
        set_task_callback(task, func_00315D40);
        return;
    }
    work->remaining = 20.0f;
    set_task_callback(task, func_003165E0);
}
