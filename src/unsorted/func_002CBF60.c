#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Node Node;

typedef struct Resource {
    u8 unknown_00[0x1C];

    struct {
        u8 unknown_00[0x94];
        void *track;
    } *data;
} Resource;

typedef struct Work {
    Resource *resource;
    u8 *textures;
    Node *node;
    u8 unknown_0C[0x90];
    void *voice;
    u8 unknown_A0[0x10];
    f32 unknown_B0;
    f32 unknown_B4;
    s32 choice;
    s8 unknown_BC;
    u8 unknown_BD[5];
    u8 wins;
    u8 line;
    s8 unknown_C4;
    u8 unknown_C5[0x13];
    f32 delay;
    s32 route;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work *work;
} Task;

extern f32 D_0042803C;
extern f32 D_004960CC[], D_004960D4[];
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern void func_002C89D0(Work *);
extern void flush_render_queue_records(void);
extern void func_00134600(f32 *, s32);
extern void sample_render_track_c_from_segment_chain(void *, f32 *, s32, f32);
extern void func_002C8490(void *, f32 *);
extern u32 advance_pseudorandom_state(s32);
extern void func_002C84A0(void *, s64);
extern void set_audio_route_gain(s32, f32);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern void set_audio_route_state(s32, s32);
extern void func_002CB740(Task *);
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline s32 start_voice(Work *work)
{
    s32 files[3] = {4534, 4535, 4536};
    s32 choice = work->line;

    work->choice = choice;
    work->unknown_B4 = 0.0f;
    return request_audio_resource_on_route(1, files[choice] | 0x20000, 0);
}

void func_002CBF60(Task *task)
{
    Work *work = task->work;

    use_textures(work->textures, 0x2000);
    use_textures(work->textures, 0x2000);
    if (work->node != 0) {
        Node *node = work->node;

        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
    }
    func_002C89D0(work);
    flush_render_queue_records();
    func_00134600(0, 0);
    work->delay -= D_0042803C;
    if (work->delay <= 0.0f) {
        f32 position[8];
        s32 count;

        sample_render_track_c_from_segment_chain(work->resource->data->track, position, -1, 0.0f);
        func_002C8490(work->voice, position);
        count = work->wins + 1;
        if (count >= 4)
            count = 3;
        work->line = advance_pseudorandom_state(8) % (u32)count;
        func_002C84A0(work->voice, work->line);
        set_audio_route_gain(0, D_004960CC[0]);
        request_audio_resource_on_route(0, 0x210AF, 0);
        set_audio_route_state(0, 0);
        work->route = start_voice(work);
        set_audio_route_gain(work->route, D_004960D4[0]);
        set_audio_route_state(work->route, 1);
        work->unknown_BC = 0;
        work->unknown_B0 = 5.0f;
        work->unknown_C4 = 1;
        set_task_callback(task, func_002CB740);
    }
}
