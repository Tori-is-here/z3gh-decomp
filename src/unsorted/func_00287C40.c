#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Request { u8 unknown_00[4]; s16 state; u8 unknown_06[0x4E]; void *data; } Request;
typedef struct Loader { Request *graph; Request *resource; void *graph_data; void *resource_data; } Loader;
typedef struct Work { u8 unknown_00[2]; s8 loaded; u8 unknown_03[5]; s8 state; u8 unknown_09[3]; f32 time; } Work;
extern Loader *g_mode_reset_word_004283BC;
extern f32 D_004960D0[];
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
extern void func_00286F60(Work *);
extern void func_00287B50();
extern void release_file_request(Request *, s32);
extern void relocate_resource_graph(void *);
extern void dispatch_registered_resource_format(void *);
static inline void play_music(s32 channel, s32 track)
{
    func_00145200(channel, 0, *D_004960D0);
    if (*D_004960D0 > 0.0f)
        func_00145040(channel, 0, track, 0);
}
void func_00287C40(u8 *task)
{
    Loader *loader = g_mode_reset_word_004283BC;
    Work *work = *(Work **)(task + 0x30);

    if (loader->resource_data == 0) {
        if (loader->resource->state != 3)
            return;
        loader->graph_data = loader->graph->data;
        loader->graph->data = 0;
        release_file_request(loader->graph, 0);
        loader->graph = 0;
        loader->resource_data = loader->resource->data;
        loader->resource->data = 0;
        release_file_request(loader->resource, 0);
        loader->resource = 0;
        relocate_resource_graph(loader->graph_data);
        dispatch_registered_resource_format(loader->resource_data);
    }
    play_music(0, 0x15);
    func_00286F60(work);
    work->loaded = 1;
    work->state = 1;
    work->time = 20.0f;
    set_task_callback(task, func_00287B50);
}
