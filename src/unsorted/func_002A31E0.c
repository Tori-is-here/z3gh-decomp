#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Task Task;

typedef struct File {
    u8 unknown_00[0x50];
    u8 *textures;
} File;

typedef struct Request {
    u8 unknown_00[0x40];
    File *file;
} Request;

typedef struct Range {
    s16 first;
    s16 last;
} Range;

typedef struct Mode {
    Request *requests[2];
    File *files[2];
    Task *tasks[1];
    Task *unknown_14;
    u8 unknown_18[0x20];
    Task *unknown_38;
    u8 unknown_3C[0x28];
    u8 *first_textures;
    u8 *second_textures;
    u8 unknown_6C[0x40];
    s32 unknown_AC;
    s32 unknown_B0;
    u8 unknown_B4[0xC];
    f32 color[4];
} Mode;

extern Mode *g_mode_reset_word_0042846C;
extern f32 D_004960CC[];
extern char D_004260A8[], D_004260B8[];
extern s32 call_sif_rpc_operation_0x21(s32);
extern s32 call_sif_rpc_operation_0x14(s32);
extern void cleanup_audio_routes(s32);
extern void release_file_request(Request *, s32);
extern s32 dispatch_registered_resource_format(u8 *);
extern void func_002952A0(Task **, u8 **, u8 **, u8 *, Range *, s32, s32, s32);
extern Task *register_tcb(void (*)(Task *), s32, s32, s32, s32, char *);
extern void func_00294F30(Task *);
extern void func_00294EE0(Task *);
extern void set_audio_route_gain(s32, f32);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern void begin_fade_decrement_with_callbacks(s32, void *, s32);
extern void func_002A3130(Task *);

void func_002A31E0(Task *task)
{
    s32 i;

    call_sif_rpc_operation_0x21(-1);
    call_sif_rpc_operation_0x14(0);
    cleanup_audio_routes(-1);
    for (i = 0; i < 2; i++) {
        g_mode_reset_word_0042846C->files[i] = g_mode_reset_word_0042846C->requests[i]->file;
        g_mode_reset_word_0042846C->requests[i]->file = 0;
        release_file_request(g_mode_reset_word_0042846C->requests[i], 0);
        g_mode_reset_word_0042846C->requests[i] = 0;
        dispatch_registered_resource_format(g_mode_reset_word_0042846C->files[i]->textures);
    }
    g_mode_reset_word_0042846C->first_textures = g_mode_reset_word_0042846C->files[0]->textures;
    g_mode_reset_word_0042846C->second_textures = g_mode_reset_word_0042846C->files[1]->textures;
    g_mode_reset_word_0042846C->unknown_AC = 4;
    g_mode_reset_word_0042846C->unknown_B0 = 0;
    g_mode_reset_word_0042846C->color[0] = 0.5f;
    g_mode_reset_word_0042846C->color[1] = 0.5f;
    g_mode_reset_word_0042846C->color[2] = 0.5f;
    g_mode_reset_word_0042846C->color[3] = 1.0f;
    {
        Range ranges[4] = {{2, 0}, {-32768, -1}, {255, 0}, {0, 0}};

        func_002952A0(g_mode_reset_word_0042846C->tasks, &g_mode_reset_word_0042846C->first_textures,
                      &g_mode_reset_word_0042846C->second_textures, g_mode_reset_word_0042846C->unknown_6C,
                      ranges, 0x8000, 0x10000, 0x200000);
    }
    g_mode_reset_word_0042846C->unknown_14 = register_tcb(func_00294F30, 0, 0x8001, 2, 0x10000, D_004260A8);
    g_mode_reset_word_0042846C->unknown_38 = register_tcb(func_00294EE0, 0, 0x800A, 2, 0x10000, D_004260B8);
    set_audio_route_gain(0, D_004960CC[0]);
    request_audio_resource_on_route(0, 0x21077, 0);
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    set_task_callback(task, func_002A3130);
}
