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

typedef struct Entry {
    s32 name, amount, points;
} Entry;

typedef struct Work {
    u8 unknown_000[0x38];
    Task *tasks[69];
    Model *models[3];
    Resource *resources[4];
    RenderNode *nodes[67];
    s32 unknown_274, unknown_278;
    u8 unknown_27C[0x5C];
    s32 total;
    u8 unknown_2DC[0x1C];
    s32 base_points;
    s32 level;
    u8 unknown_300[8];
    s32 values[66];
    s32 step;
    s32 delay;
    s32 first;
    s32 count;
    s32 rate;
    Entry entries[32];
} Work;

extern Work *g_mode_reset_word_004284DC;
extern s8 D_0046A5D6[];
extern Pad D_0058664C[];
extern const f32 D_0040EA20[], D_0040EA9C[];
extern const s32 D_0040EAB0[];
extern f32 func_0011F068(f32);
extern void func_00294F90(Task *, f32, f32);
extern void func_002952A0(Task **, Model **, Resource **, RenderNode **, const s16 *, s32, s32, s32);
extern void func_002C1500(s32);
extern void func_002C1EF0(Task *);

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

static inline s32 get_rest(s32 number)
{
    s32 extra = 0;

    if (number >= 10000)
        extra = 10000;
    return number % 10000 + extra;
}

static inline void show_number(s32 high, s32 low, s32 number)
{
    func_00294F90(g_mode_reset_word_004284DC->tasks[high], number / 10000, 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->tasks[low], get_rest(number), 0.0f);
}

static inline s32 get_points(s32 points)
{
    return points * g_mode_reset_word_004284DC->rate / 100;
}

static inline s32 is_empty(s32 value)
{
    return !value;
}

static inline s32 is_low(s32 index)
{
    return index < 22;
}

static inline void add_entry(s32 name, s32 amount, s32 points)
{
    s32 number = g_mode_reset_word_004284DC->count++;
    Entry *entry = &g_mode_reset_word_004284DC->entries[number];

    entry->name = name;
    entry->amount = amount;
    entry->points = points;
}

void func_002C2290(Task *task)
{
    s16 base_commands[12] = {295, 32, -32765, -1, 296, 33, -32764, -1, 255, 0, 0, 0};
    s32 index;
    s32 value;
    s32 total;

    if (D_0058664C[D_0046A5D6[0]].pressed & 0x5000)
        g_mode_reset_word_004284DC->delay = 1;
    if (--g_mode_reset_word_004284DC->delay > 0)
        return;
    index = g_mode_reset_word_004284DC->step;
    if (index >= 32) {
        s16 total_commands[16] = {297, 34, -32763, -1, 298, 35, -32762, -1, 293, 30, 3, -1, 255, 0, 0, 0};
        s32 i;

        show_commands(total_commands);
        total = g_mode_reset_word_004284DC->base_points * g_mode_reset_word_004284DC->rate / 100;
        for (i = 0; i < g_mode_reset_word_004284DC->count; i++)
            total += g_mode_reset_word_004284DC->entries[i].points;
        g_mode_reset_word_004284DC->total += total;
        show_number(42, 41, total);
        set_callback(task, func_002C1EF0);
        return;
    }
    if (index == 0) {
        show_commands(base_commands);
        total = g_mode_reset_word_004284DC->base_points * g_mode_reset_word_004284DC->rate / 100;
        show_number(40, 39, total);
    } else {
        value = g_mode_reset_word_004284DC->values[index];
        if (is_low(index)) {
            s32 limit = D_0040EAB0[index];
            s32 amount;

            amount = limit;
            if (value < limit)
                amount = value;
            if (index == 13)
                amount = 100 - amount;
            add_entry(index + 40, value,
                      get_points(func_0011F068((f32)(g_mode_reset_word_004284DC->level + 1) *
                                               ((f32)amount * D_0040EA20[index]) / (f32)limit)));
            if (index > 6)
                g_mode_reset_word_004284DC->first++;
            func_002C1500(g_mode_reset_word_004284DC->first);
        } else {
            for (;;) {
                if (!is_empty(value)) {
                    if (index == 24)
                        add_entry(
                            value + 71, -1,
                            get_points((f32)(g_mode_reset_word_004284DC->level + 1) * D_0040EA9C[value]));
                    else
                        add_entry(
                            index + 40, -1,
                            get_points((f32)(g_mode_reset_word_004284DC->level + 1) * D_0040EA20[index]));
                    g_mode_reset_word_004284DC->first++;
                    func_002C1500(g_mode_reset_word_004284DC->first);
                    break;
                }
                index++;
                if (index >= 32) {
                    g_mode_reset_word_004284DC->step = index;
                    g_mode_reset_word_004284DC->delay = 0;
                    func_002C2290(task);
                    return;
                }
                value = g_mode_reset_word_004284DC->values[index];
            }
        }
    }
    g_mode_reset_word_004284DC->step = index + 1;
    g_mode_reset_word_004284DC->delay = 30;
}
