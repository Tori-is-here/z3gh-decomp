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

typedef struct Request {
    u8 unknown_00[0x10];
    s32 kind;
    s32 answer;
    u8 unknown_18[0x18];
} Request;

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
extern u16 D_0058664E[][0x5C];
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

extern f32 D_0042803C;
extern s32 D_00427D20;
extern s32 *D_0040E980[];
extern s32 D_004C71A8[], D_004C722C[];
extern const char D_004264F0[], D_00426500[];
extern Task *register_tcb(TaskCallback, TaskCallback, u32, u32, u32, const char *);
extern void func_002C2930(Task *);
extern void func_002C2DF0(Task *);
extern void func_002C3400(Task *);
extern void func_002C3650(Task *);
extern void func_002C4B40(Task *);
extern void func_002C7BD0(Request *);

static inline void show_number(void *model, s32 number)
{
    func_00294F90(model, number, 0.0f);
}

static inline s32 get_low_digits(s32 number)
{
    s32 extra;

    if (number >= 10000)
        extra = 10000;
    else
        extra = 0;
    return number % 10000 + extra;
}

static inline s32 get_next_score(void)
{
    Menu *menu = g_mode_reset_word_004284DC;

    return D_0040E980[menu->character][menu->level_number];
}

void func_002C4C60(Task *task)
{
    s32 *total = &g_mode_reset_word_004284DC->score;
    s32 score = *total;
    s32 step = g_mode_reset_word_004284DC->pending_score;
    s32 left;

    if (!(D_0058664E[D_0046A5D6[0]][0] & 0x5000)) {
        f32 limit = D_00427D20 * D_0042803C;

        if (!(step <= limit))
            step = limit;
    }
    score += step;
    if (score >= 9999999) {
        score = 9999999;
        *total = score;
        g_mode_reset_word_004284DC->pending_score = 0;
    } else {
        *total = score;
        g_mode_reset_word_004284DC->pending_score -= step;
    }
    for (;;) {
        left = get_next_score();
        if (left == 0 || g_mode_reset_word_004284DC->level_number >= 99)
            goto last_level;
        left -= score;
        if (left > 0)
            break;
        if (g_mode_reset_word_004284DC->point_limit == 0) {
            s16 commands[8] = {3, 1, -32766, -1, 255, 0, 0, 0};

            load_commands(commands);
        }
        g_mode_reset_word_004284DC->level_number++;
        g_mode_reset_word_004284DC->point_limit++;
        g_mode_reset_word_004284DC->points++;
        show_number(g_mode_reset_word_004284DC->level, g_mode_reset_word_004284DC->level_number);
        continue;
    last_level:
        left = 0;
        break;
    }
    show_number(g_mode_reset_word_004284DC->score_high, score / 10000);
    show_number(g_mode_reset_word_004284DC->score_low, get_low_digits(score));
    show_number(g_mode_reset_word_004284DC->next_high, left / 10000);
    show_number(g_mode_reset_word_004284DC->next_low, get_low_digits(left));
    if (g_mode_reset_word_004284DC->pending_score != 0)
        return;
    {
        Request request;
        if (g_mode_reset_word_004284DC->point_limit == 0) {
            if (D_004C722C[0] != 0) {
                s16 commands[12] = {547, 28, -32768, -1, 548, 29, -32766, -1, 255, 0, 0, 0};

                load_commands(commands);
                show_number(g_mode_reset_word_004284DC->reward, D_004C71A8[0]);
                g_mode_reset_word_004284DC->reward_task =
                    register_tcb(func_002C2930, NULL, g_mode_reset_word_004284DC->priority + 0x44, 2,
                                 g_mode_reset_word_004284DC->group, D_00426500);
                set_callback(task, func_002C3650);
            } else {
                set_callback(task, func_002C3400);
            }
        } else {
            s16 commands[8] = {34, 27, 82, -1, 255, 0, 0, 0};

            load_commands(commands);
            g_mode_reset_word_004284DC->notice =
                register_tcb(func_002C2DF0, NULL, g_mode_reset_word_004284DC->priority + 0x1E, 2,
                             g_mode_reset_word_004284DC->group, D_004264F0);
            request.kind = 3;
            request.answer = 0;
            func_002C7BD0(&request);
            play_sound(24);
            set_callback(task, func_002C4B40);
        }
    }
}
