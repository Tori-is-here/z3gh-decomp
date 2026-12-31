#include "m2c_prelude.h"

typedef struct Model Model;
typedef struct Resource Resource;
typedef struct RenderNode RenderNode;

typedef struct Task {
    u8 unknown_00[0x1C];
    void (*callback)(struct Task *);
} Task;

typedef struct Pad {
    u16 pressed;
    u8 unknown_02[0xB6];
} Pad;

typedef struct Work {
    u8 unknown_000[0x38];
    Task *tasks[69];
    Model *models[3];
    Resource *resources[4];
    RenderNode *nodes[67];
    s32 unknown_274, unknown_278;
    u8 unknown_27C[0x19C];
    s32 first;
    s32 count;
} Work;

extern Work *g_mode_reset_word_004284DC;
extern s8 D_0046A5D6[];
extern f32 D_004960D0[];
extern Pad D_0058664E[], D_00586652[], D_005866B2[];
extern s32 func_00145040(s32, s32, s32, s32);
extern s32 func_00145200(s32, s32, f32);
extern void func_002952A0(Task **, Model **, Resource **, RenderNode **, const s16 *, s32, s32, s32);
extern void func_002BD7D0(u64, u8);
extern void func_002C1500(s32);
extern void func_002C4C60(Task *);
extern void collect_render_node_graph(RenderNode *, s32);
extern void retire_tcb_record(Task *);

static inline void set_callback(Task *task, void (*callback)(Task *))
{
    task->callback = callback == NULL ? NULL : callback;
}

static inline void show_commands(const s16 *commands)
{
    Work *work = g_mode_reset_word_004284DC;

    func_002952A0(work->tasks, work->models, work->resources, work->nodes, commands, work->unknown_274,
                  work->unknown_278, 0x600000);
}

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void release_line(s32 line)
{
    if (g_mode_reset_word_004284DC->nodes[28 + line] != 0) {
        collect_render_node_graph(g_mode_reset_word_004284DC->nodes[28 + line], 1);
        g_mode_reset_word_004284DC->nodes[28 + line] = 0;
    }
    if (g_mode_reset_word_004284DC->tasks[35 + line] != 0) {
        retire_tcb_record(g_mode_reset_word_004284DC->tasks[35 + line]);
        g_mode_reset_word_004284DC->tasks[35 + line] = 0;
    }
}

/* Scrolls the list of battle results, six lines at a time, until it is confirmed. */
void func_002C1EF0(Task *task)
{
    s32 player = D_0046A5D6[0];
    s32 pressed = D_0058664E[player].pressed;
    s32 repeated = D_00586652[player].pressed | D_005866B2[player].pressed;
    s32 first;

    if (pressed & 1) {
        func_002BD7D0(0x0020000000200000, 1 << player);
        return;
    }
    if (pressed & 0x5000) {
        s32 i;

        play_sound(5);
        for (i = 0; i < 32; i++)
            release_line(i);
        set_callback(task, func_002C4C60);
        return;
    }
    first = g_mode_reset_word_004284DC->first;
    switch (repeated & 0x50) {
    case 0x10:
        if (first == 0)
            return;
        first--;
        break;
    case 0x40:
        if (first >= g_mode_reset_word_004284DC->count - 6)
            return;
        first++;
        break;
    default:
        return;
    }
    play_sound(2);
    func_002C1500(first);
    {
        s16 commands[8] = {293, 30, 3, -1, 255, 0, 0, 0};

        if (first == 0)
            release_line(2);
        else if (first == g_mode_reset_word_004284DC->count - 6)
            release_line(3);
        if (g_mode_reset_word_004284DC->first == 0) {
            show_commands(commands);
        } else if (g_mode_reset_word_004284DC->first == g_mode_reset_word_004284DC->count - 6) {
            *(s8 *)commands = 0x26;
            commands[1] = 0x1F;
            commands[2] = 5;
            show_commands(commands);
        }
        g_mode_reset_word_004284DC->first = first;
    }
}
