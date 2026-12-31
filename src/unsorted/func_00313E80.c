#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Request { u8 unknown_00[4]; s16 state; u8 unknown_06[0x4E]; void *data; } Request;
typedef struct Mode { Request *layout_request; Request *texture_request; void *update_task; s32 unknown_0C; u8 *draw_task; } Mode;
typedef struct Source { u8 unknown_00[0x14]; void **nodes; } Source;
typedef struct Work {
    Source *layout; u8 *textures; s32 dialog; s32 unknown_0C; u8 unknown_10[0xD]; s8 level; u8 unknown_1E[0x22]; f32 time;
    s32 unknown_44; u8 unknown_48[0x10]; void *node;
} Work;
typedef struct Params { Work *work; s32 delay; } Params;
typedef struct Task { u8 unknown_00[0x30]; Params params; } Task;
extern Mode *D_00428568;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern u8 D_00578811[], D_005793E4[], D_00578840[], D_0046A5CC[];
extern s16 D_00578812[], D_00578816[], D_00578826[], D_004960B4[];
extern s8 D_0046A5D6[];
extern char D_00427510[], D_00427530[];
extern void cleanup_audio_routes(s32);
extern s32 func_0031C630(void);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void initialize_scene_audio_route_zero(void);
extern void release_file_request(Request *, s32);
extern void relocate_resource_graph(void *);
extern void dispatch_registered_resource_format(void *);
extern void *register_tcb(void *, s32, s32, s32, s32, void *);
extern void *memset(void *, s32, u32);
extern void func_002828A0(s32);
extern void set_render_runtime_word_00231E00(s32);
extern s32 func_00283360(s32, s32, s32, s32, s32, s32, s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void *build_render_node_from_source(void *, f32);
extern void func_002FABB0(void);
extern void func_002F3080(void *, s16);
extern void func_002F2CE0(void *, s32, s32);
extern void func_003136A0(), func_00313650(), func_00313DE0(), func_003139D0();
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
static inline u8 get_message(s32 kind)
{
    u8 message = 0;

    message |= (u8)(kind ? 4 : 2);
    return message;
}
void func_00313E80(Task *task)
{
    Params *params = &task->params;
    Work *work = params->work;
    Mode *mode = D_00428568;

    if (params->delay != 0) {
        if (params->delay == 10 && D_00578811[0] != 0)
            cleanup_audio_routes(-1);
        params->delay--;
        return;
    }
    if (mode->texture_request->state != 3)
        return;
    if (func_0031C630() != 1)
        return;
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    if (D_00578811[0] != 0)
        initialize_scene_audio_route_zero();
    D_00578811[0] = 1;
    work->layout = mode->layout_request->data;
    mode->layout_request->data = 0;
    release_file_request(mode->layout_request, 0);
    mode->layout_request = 0;
    work->textures = mode->texture_request->data;
    mode->texture_request->data = 0;
    release_file_request(mode->texture_request, 0);
    mode->texture_request = 0;
    relocate_resource_graph(work->layout);
    dispatch_registered_resource_format(work->textures);
    mode->update_task = register_tcb(func_003136A0, 0, 0x1001, 8, 2, D_00427510);
    mode->draw_task = register_tcb(func_00313650, 0, 0x3000, 8, 2, D_00427530);
    memset(mode->draw_task + 0x30, 0, 0x10);
    D_0046A5CC[0] = 1;
    func_002828A0(0);
    if (D_004960B4[0] != 0)
        set_render_runtime_word_00231E00(1);
    else
        set_render_runtime_word_00231E00(0);
    if (D_00578812[0] == 0) {
        work->dialog = func_00283360(5, get_message(D_0046A5D6[0]), 1, -1, 0, 0, 0, 3);
        work->unknown_0C = 0;
        use_textures(work->textures, 0x2000);
        work->node = build_render_node_from_source(work->layout->nodes[0], 0.0f);
        work->time = 60.0f;
        work->unknown_44 = 0;
        set_task_callback(task, func_00313DE0);
        return;
    } else {
        use_textures(work->textures, 0x2000);
        work->node = build_render_node_from_source(work->layout->nodes[0], 0.0f);
        func_002FABB0();
        func_002F3080(D_00578840, D_00578816[0]);
        func_002F2CE0(D_00578840, 0, D_0046A5D6[0]);
        work->level = D_00578826[0] = D_005793E4[0];
        work->time = 60.0f;
        work->unknown_44 = 0;
        set_task_callback(task, func_003139D0);
    }
}
