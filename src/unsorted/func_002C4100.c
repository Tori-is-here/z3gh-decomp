#include "m2c_prelude.h"

typedef struct Task Task;
typedef void (*TaskCallback)(Task *);

struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
};

typedef struct Digits {
    void *value;
    void *shadow;
} Digits;

typedef struct Menu {
    u8 unknown_000[0x38];
    void *models[3];
    void *level;
    void *score_low;
    void *score_high;
    void *next_low;
    void *next_high;
    Digits spent_digits[7];
    u8 unknown_090[0x20];
    Task *notice;
    u8 unknown_0B4[8];
    void *points_left;
    u8 unknown_0C0[8];
    void *reward;
    u8 unknown_0CC[0x7C];
    Task *reward_task;
    u8 tasks[0xC];
    u8 resources[0x10];
    u8 nodes[0x10C];
    u32 priority;
    u32 group;
    u8 unknown_27C[0xC];
    s32 character;
    u8 unknown_28C[0xC];
    s32 level_number;
    s32 spent[7];
    s32 minimum[7];
    s32 score;
    s32 pending_score;
    u8 unknown_2DC[0x124];
    s32 point_limit;
    s32 points;
    s32 selected;
} Menu;

extern Menu *g_mode_reset_word_004284DC;
extern s8 D_0046A5D6[];
extern u16 D_0058664E[][0x5C], D_00586652[][0x5C], D_005866B2[][0x5C];
extern f32 D_004960D0[];
extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_00294F90(void *, f32, f32);
extern void func_002952A0(void *, void *, void *, void *, const void *, s32, s32, s32);

static inline void play_sound(s32 number)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, number, NULL);
}

static inline void load_commands(const s16 *commands)
{
    Menu *menu = g_mode_reset_word_004284DC;

    func_002952A0(menu->models, menu->tasks, menu->resources, menu->nodes, commands, menu->priority,
                  menu->group, 0x600000);
}

static inline void set_callback(Task *task, TaskCallback callback)
{
    task->callback = callback == NULL ? NULL : callback;
}

extern void func_002BD7D0(u64, u8);
extern void func_002C3E50(Task *);
extern void func_002C3F90(Task *);

static inline void show_number(void *model, s32 number)
{
    func_00294F90(model, number, 0.0f);
}

static inline void show_spent(s32 selected)
{
    show_number(g_mode_reset_word_004284DC->points_left, g_mode_reset_word_004284DC->points);
    show_number(g_mode_reset_word_004284DC->spent_digits[selected].value,
                g_mode_reset_word_004284DC->spent[selected]);
    show_number(g_mode_reset_word_004284DC->spent_digits[selected].shadow,
                g_mode_reset_word_004284DC->spent[selected]);
}

void func_002C4100(Task *task)
{
    s32 player = D_0046A5D6[0];
    s32 selected = g_mode_reset_word_004284DC->selected;
    s32 pressed = D_0058664E[player][0];
    s32 repeated = D_00586652[player][0] | D_005866B2[player][0];

    if (pressed & 1) {
        func_002BD7D0(0x0040004080800000ULL, 1 << player);
        return;
    }
    if (pressed & 0x5000) {
        s16 commands[8] = {28, 22, -32746, -1, 255, 0, 0, 0};

        if (g_mode_reset_word_004284DC->points != 0) {
            load_commands(commands);
            play_sound(6);
            set_callback(task, func_002C3F90);
            return;
        }
        commands[2] = 0x8010;
        load_commands(commands);
        play_sound(3);
        set_callback(task, func_002C3E50);
        return;
    }
    if (repeated & 0x20) {
        if (g_mode_reset_word_004284DC->points > 0 && g_mode_reset_word_004284DC->spent[selected] < 20) {
            play_sound(2);
            g_mode_reset_word_004284DC->points--;
            g_mode_reset_word_004284DC->spent[selected]++;
            show_spent(selected);
            return;
        }
        play_sound(6);
        return;
    }
    if (repeated & 0x80) {
        if (g_mode_reset_word_004284DC->points != g_mode_reset_word_004284DC->point_limit &&
            g_mode_reset_word_004284DC->spent[selected] > g_mode_reset_word_004284DC->minimum[selected]) {
            play_sound(2);
            g_mode_reset_word_004284DC->points++;
            g_mode_reset_word_004284DC->spent[selected]--;
            show_spent(selected);
            return;
        }
        play_sound(6);
        return;
    }
    switch (repeated & 0x50) {
    case 0x10:
        selected = (selected + 6) % 7;
        break;
    case 0x40:
        selected = (selected + 1) % 7;
        break;
    default:
        return;
    }
    play_sound(2);
    {
        s16 commands[12] = {22, 20, 0, -1, 23, 24, 0, -1, 255, 0, 0, 0};

        commands[2] = selected + 0x25;
        commands[6] = (selected + 8) | 0x8000;
        load_commands(commands);
    }
    g_mode_reset_word_004284DC->selected = selected;
}
