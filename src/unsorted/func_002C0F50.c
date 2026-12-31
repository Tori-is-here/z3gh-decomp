#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct FileRequest {
    u8 unknown_00[4];
    s16 state;
    u8 unknown_06[0x4E];
    void *data;
} FileRequest;

typedef struct Track {
    u8 unknown_00[0x98];
    void *segments;
} Track;

typedef struct Model {
    u8 unknown_00[0x1C];
    Track *track;
} Model;

typedef struct Files {
    FileRequest *requests[3];
    Model *model;
    u8 *textures;
    void *object;
} Files;

typedef struct Work {
    u8 unknown_00[0x54];
    s32 object;
    u8 unknown_58[0x19];
    u8 state;
    u8 index;
    u8 count;
    u8 unknown_74;
    u8 step;
    u8 unknown_76[2];
    u8 mode;
    u8 unknown_79[3];
    f32 time;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work *work;
} Task;

extern Files *g_mode_reset_word_004284D8;
extern s32 g_mode_reset_word_00427D14;

typedef struct Save {
    u8 unknown_00[0xAA];
    s8 cleared;
    s8 is_complete;
} Save;

extern Save D_0046A5B0;

extern u8 D_00495599[];
extern const s16 D_0040E570[];

typedef struct Settings {
    u8 unknown_00[0x1C];
    s16 is_16_9;
    u8 unknown_1E[0x16];
    f32 music_volume;
} Settings;

extern Settings D_00496098;

extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void release_file_request(FileRequest *, s32);
extern void relocate_resource_graph(void *);
extern s32 dispatch_registered_resource_format(void *);
extern void func_001A7790(void *);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void set_audio_route_gain(s32, f32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_state(s32, s32);
extern void set_render_runtime_word_00231E00(s32);
extern void set_resource_translation_context(u8 *, s32);
extern void func_002BF790(Work *);
extern void sample_render_track_c_from_segment_chain(void *, f32 *, s32, f32);
extern void func_002C8490(s32, f32 *);
extern void func_00285860(void);
extern void func_00285780(s32, s32);
extern void func_002C1290(void);
extern void func_002BF4C0(Work *);
extern void func_002C0E50(void *);
extern void func_002BFDE0(void *);
extern void func_002C0620(void *);

static inline void take_files(Files *files)
{
    files->model = files->requests[0]->data;
    files->requests[0]->data = 0;
    release_file_request(files->requests[0], 0);
    files->requests[0] = 0;
    files->textures = files->requests[1]->data;
    files->requests[1]->data = 0;
    release_file_request(files->requests[1], 0);
    files->requests[1] = 0;
    relocate_resource_graph(files->model);
    dispatch_registered_resource_format(files->textures);
    files->object = files->requests[2]->data;
    files->requests[2]->data = 0;
    release_file_request(files->requests[2], 0);
    files->requests[2] = 0;
    func_001A7790(files->object);
}

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
}

static inline void start(Work *work)
{
    work->time = 35.0f;
    work->state = 3;
    work->step = 7;
    func_002BF4C0(work);
}

static inline void open_screen(void)
{
    Files *files = g_mode_reset_word_004284D8;
    if (D_00496098.is_16_9)
        set_render_runtime_word_00231E00(1);
    else
        set_render_runtime_word_00231E00(0);
    use_textures(files->textures, 0x1000);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline s32 is_locked(s32 index)
{
    s32 locked = 1;
    if (D_0046A5B0.is_complete)
        locked = 0;
    else if (index < 11 && D_00495599[D_0040E570[index]] > 0)
        locked = 0;
    return locked;
}

/* When the files of the training menu are loaded, starts its music and picks the first screen. */
void func_002C0F50(Task *task)
{
    f32 position[8];
    Work *work = task->work;
    Files *files = g_mode_reset_word_004284D8;
    if (files->requests[1]->state != 3)
        return;
    take_files(files);
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    set_audio_route_gain(0, D_00496098.music_volume);
    request_audio_resource_on_route(0, 0x210AE, 0);
    set_audio_route_state(0, 0);
    open_screen();
    func_002BF790(work);
    work->state = 1;
    work->step = 1;
    work->time = 35.0f;
    sample_render_track_c_from_segment_chain(files->model->track->segments, position, -1, 0.0f);
    func_002C8490(work->object, position);
    switch (work->mode) {
    case 0:
        set_task_callback(task, func_002C0E50);
        break;
    case 1:
        func_00285860();
        func_00285780(-1, -1);
        func_002C1290();
        break;
    case 3: {
        s32 index = g_mode_reset_word_00427D14;
        if (is_locked(index)) {
            work->index = index;
            work->count = D_0046A5B0.cleared + 1;
            if (work->count >= 12)
                work->count = 12;
            start(work);
            set_task_callback(task, func_002BFDE0);
            break;
        }
    }
    case 2:
        work->index = g_mode_reset_word_00427D14;
        work->count = D_0046A5B0.cleared;
        start(work);
        set_task_callback(task, func_002C0620);
    }
}
