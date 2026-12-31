#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Source {
    u8 unknown_00[0x14];
    void **nodes;
    u8 unknown_18[4];
    void **timelines;
} Source;

typedef struct Screen {
    u8 unknown_00[8];
    Source *source;
    u8 *textures;
} Screen;

typedef struct Work {
    s8 state;
    s8 loaded;
    s8 result;
    s8 is_random;
    s8 character;
    s8 costume;
    u8 flags;
    u8 second_player;
    u8 unknown_08;
    u8 count;
    u8 stage;
    u8 unknown_0B;
    u8 option;
    u8 choice;
    u8 unknown_0E[2];
    s64 shown;
    s64 wanted;
    s64 allowed;
    void *ring;
    void *model;
    void *voice;
    s32 request;
    u8 unknown_38[0x14];
    void *portrait;
    void *node;
    u8 unknown_54[8];
    f32 value;
    f32 goal;
    f32 step;
    u8 unknown_68[0x10];
    s8 *costumes;
} Work;

typedef struct Selection {
    s32 unknown_00;
    s16 characters[2];
    s16 portraits[2];
    s8 costumes[2];
    u8 unknown_0E[2];
    s8 pending[2];
    u8 options[2];
    u8 choices[2];
} Selection;

extern Screen *g_mode_reset_word_004283B0;
extern s16 D_00422B30[];
extern void func_002862F0(void *, s16);
extern void func_002BE9B0(void *, s16, s16);
extern void func_00281910();
extern void collect_render_node_graph();
extern void *build_render_node_from_source(void *, f32);
extern void func_00304560(s16, f32, f32);
extern void func_00286260(s16, f32, f32);
extern void func_002BE9D0(s16, f32, f32);
extern Selection D_00543C20;
extern s8 func_002822F0(s16, s32);
extern void func_0027F2A0(s32);
extern void func_00304180(void *, s64);
extern void func_0027F4B0(Work *);
extern void func_00280A40(u8 *);
extern void func_00280FD0(u8 *);
extern void func_002812E0(u8 *);
extern void func_002BEA30(void *, s16, s16);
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

static inline void store_selection(Work *work)
{
    Selection *selection = &D_00543C20;
    s16 player = work->second_player;

    D_00543C20.characters[player] = work->character;
    selection->portraits[player] = work->is_random ? 38 : work->character;
    selection->costumes[player] = work->costume;
    selection->options[player] = work->option;
    selection->choices[player] = work->choice;
}

static inline void update_ring(Work *work)
{
    s64 wanted;
    s32 count;
    s32 i;

    if (work->request != 0)
        return;
    wanted = work->wanted;
    if (work->shown == wanted)
        return;
    work->shown = wanted & work->allowed;
    work->wanted = wanted & work->allowed;
    count = 0;
    for (i = 0; i < 39; i++) {
        if (work->shown & (1LL << i))
            count++;
    }
    work->count = count;
    func_0027F2A0(1);
    func_00304180(work->ring, work->shown);
}

/* Runs one player of the character choice. */
void func_00281470(u8 *task)
{
    Selection *selection = &D_00543C20;
    Work *work = *(Work **)(task + 0x30);
    s8 costume;

    update_ring(work);
    func_0027F4B0(work);
    if (selection->pending[work->second_player] != -1) {
        work->costume = selection->pending[work->second_player];
        selection->pending[work->second_player] = -1;
        store_selection(work);
        costume = func_002822F0(work->second_player, 0);
        work->costume = costume;
        work->costumes[work->character + 0x420] = costume;
        if (work->voice)
            func_002BEA30(work->voice, D_00422B30[work->character], work->costume);
    }
    switch (work->stage) {
    case 1: {
        Work *work = *(Work **)(task + 0x30);

        if (work->result != 1) {
            work->request = 0;
            work->result = 1;
            work->unknown_0B = 0;
            if (work->model != 0)
                func_002862F0(work->model, work->character);
            if (work->voice != 0)
                func_002BE9B0(work->voice, D_00422B30[work->character], work->costume);
            start_fade(task, 0.5f, 30.0f);
        }
        return;
    }
    case 7:
        func_002812E0(task);
        return;
    case 2:
    case 3:
    case 4:
        func_00280A40(task);
        return;
    case 6: {
        Work *work = *(Work **)(task + 0x30);

        if (work->unknown_0B == 3) {
            load_node(work);
            work->request = 0;
            work->state = 4;
            work->result = -1;
            work->unknown_0B = 0;
            set_task_callback(task, func_00281910);
        }
        return;
    }
    case 5:
        func_00280FD0(task);
        return;
    case 0:
        break;
    }
}
