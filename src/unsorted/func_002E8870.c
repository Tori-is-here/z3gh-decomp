#include "m2c_prelude.h"

typedef struct Request { u8 unknown_00[4]; s16 state; u8 unknown_06[0x4E]; void *data; } Request;
typedef struct Work { Request *model_request, *resource_request, *extra_request; void *extra, *model, *resource; u8 unknown_018[0x330]; void *task; u8 unknown_34C[0x1C]; s32 left, right; u8 unknown_370[0x34]; s32 unknown_3A4; u8 unknown_3A8[0x28]; s32 unknown_3D0; u8 unknown_3D4[0x70]; s32 frame; } Work;
extern Work *g_mode_reset_word_00428500;
extern void *D_00428514;
extern f32 D_004960CC[];
extern s16 func_002C84B0(s32);
extern void relocate_resource_graph(void *);
extern void release_file_request(Request *, s32);
extern void begin_fade_decrement(s32, s32);
extern void func_002E7640(void);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void retire_tcb_record(void *);
extern void *register_tcb(void *, void *, u32, u32, u32, const char *);
extern void func_002E9060();
extern void func_001A7790(void *);
extern void func_002DB610(void *, void *, void *, s32);
static inline s32 requests_ready(Work *work)
{
    if (work->model_request->state == 3) {
        if (work->resource_request->state != 3)
            return 0;
        return 1;
    }
    return 0;
}
static inline void take_model(Work *work)
{
    work->model = work->model_request->data;
    work->resource = work->resource_request->data;
    relocate_resource_graph(work->model);
    work->model_request->data = 0;
    work->resource_request->data = 0;
    release_file_request(work->model_request, 0);
    release_file_request(work->resource_request, 0);
    work->model_request = 0;
    work->resource_request = 0;
}
static inline void take_extra(void)
{
    Work *work = g_mode_reset_word_00428500;
    work->extra = work->extra_request->data;
    func_001A7790(work->extra);
    func_002DB610(work->extra, work->model, work->resource, 0x182);
    work->extra_request->data = 0;
    release_file_request(work->extra_request, 0);
    work->extra_request = 0;
}
void func_002E8870(void)
{
    Work *work = g_mode_reset_word_00428500;

    if (requests_ready(work) != 1 || work->frame == 0) {
        work->frame++;
        return;
    } else {
        Work *current;
        if (func_002C84B0(work->left) == 1)
            return;
        if (func_002C84B0(work->right) == 1)
            return;
        current = g_mode_reset_word_00428500;
        if (current->extra_request->state != 3)
            return;
        take_model(current);
        begin_fade_decrement(-1, 0);
        func_002E7640();
        set_audio_route_gain(0, *D_004960CC);
        set_audio_route_state(0, 0);
        request_audio_resource_on_route(0, 0x210B2, 0);
        retire_tcb_record(D_00428514);
        D_00428514 = 0;
        work->task = register_tcb(func_002E9060, 0, 0x5000, 0x4000, 2, "Option main");
        work->unknown_3A4 = 0;
        work->unknown_3D0 = 0;
        take_extra();
    }
}
