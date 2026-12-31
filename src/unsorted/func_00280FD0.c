#include "m2c_prelude.h"
#include "task_callback.h"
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
typedef struct Source { u8 unknown_00[0x14]; void **nodes; } Source;
typedef struct Screen { u8 unknown_00[8]; Source *source; u8 *textures; } Screen;
typedef struct Work {
    s8 state; s8 loaded; s8 result; u8 unknown_03; s8 character; s8 costume; u8 flags; u8 second_player;
    u8 unknown_08[3]; s8 unknown_0B; u8 unknown_0C[0x20]; void *model; void *voice; void *request; u8 unknown_38[0x18];
    void *node; u8 unknown_54[8]; f32 value; f32 goal; f32 step;
} Work;
extern Screen *g_mode_reset_word_004283B0;
extern s16 D_00422B30[];
extern s8 func_002EC9F0(void *);
extern void func_002ECAC0(void *);
extern void func_002862F0(void *, s16);
extern void func_002BE9B0(void *, s16, s16);
extern void func_00281910();
extern void collect_render_node_graph();
extern void *build_render_node_from_source(void *, f32);
extern void func_00304560(s16, f32, f32);
extern void func_00286260(s16, f32, f32);
extern void func_002BE9D0(s16, f32, f32);
static inline void load_node(Work *work)
{
    s32 side = !work->second_player;
    Screen *screen = g_mode_reset_word_004283B0;

    if (work->loaded != 1) {
        work->loaded = 1;
        use_textures(screen->textures, 0x3000);
        if (work->node)
            collect_render_node_graph(work->node, 1);
        work->node = build_render_node_from_source(screen->source->nodes[side], 0.0f);
    }
}
static inline void start_fade(u8 *task, f32 goal, f32 frames)
{
    Work *work = *(Work **)(task + 0x30);

    work->goal = goal;
    work->step = (goal - work->value) / frames;
    work->value += work->step;
    func_00304560(work->second_player, goal, frames);
    func_00286260(work->second_player, goal, frames);
    func_002BE9D0(work->second_player, goal, frames);
}
void func_00280FD0(u8 *task)
{
    Work *work = *(Work **)(task + 0x30);

    s8 result;

    if (work->state == 4) {
        work->result = -1;
        work->flags &= ~8;
        load_node(work);
        start_fade(task, 1.0f, 10.0f);
        set_task_callback(task, func_00281910);
    return;
    }
        if (work->request == 0)
            return;
        result = func_002EC9F0(work->request);
        if (result == -1)
            return;
    if (result == 0) {
            func_002ECAC0(work->request);
            work->request = 0;
            work->state = 4;
            work->result = -1;
            work->unknown_0B = 0;
            load_node(work);
            set_task_callback(task, func_00281910);
    return;
    }
    if (result != 1)
        return;
    {
            func_002ECAC0(work->request);
            work->request = 0;
            work->result = 1;
            work->unknown_0B = 0;
            if (work->model != 0)
                func_002862F0(work->model, work->character);
            if (work->voice != 0)
                func_002BE9B0(work->voice, D_00422B30[work->character], work->costume);
            start_fade(task, 0.5f, 30.0f);
    }
}
