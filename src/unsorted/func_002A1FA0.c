#include "m2c_prelude.h"

typedef struct Task Task;
typedef void (*TaskCallback)(Task *);

struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
};

typedef struct Group {
    s16 item;
    s16 unknown_02;
    s32 count;
} Group;

typedef struct Menu {
    u8 unknown_00[0x10];
    Task *tasks[18];
    Task *selector;
    s32 unknown_5C;
    Task *random_task;
    void *models_64;
    void *models_68;
    void *models_6C;
    u8 unknown_70[0x1C];
    void *nodes[8];
    u8 unknown_AC[8];
    s32 group;
    s32 selected;
    s32 unknown_BC;
    u8 unknown_C0[16];
} Menu;

typedef struct Save {
    u8 unknown_00000[0x2AFBC];
    s32 cards;
    u8 unknown_2AFC0[0x29];
    u8 items[0x23D];
    u8 extras[1];
} Save;

extern Menu *g_mode_reset_word_0042846C;
extern s8 D_0046A5D6[], D_004960D9[];
extern u16 D_0058664E[][0x5C], D_00586652[][0x5C], D_005866AE[][0x5C], D_005866B2[][0x5C];
extern Group D_0040CF80[], D_0040D0D0[];
extern Save D_0046A5B0;
extern f32 D_004960CC[], D_004960D0[];
extern u8 D_004260C8[];
extern void collect_render_node_graph(void *, s32);
extern void func_002A15B0(Task *);
extern void func_002A19B0(Task *);
extern void func_002A29E0(Task *);
extern Task *register_tcb(TaskCallback, s32, u32, s32, s32, void *);
extern void retire_tcb_record(Task *);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_00145200(s32, s32, f32);
extern void func_00294F80(Task *, void *);
extern void func_00294F90(Task *, f32, f32);
extern void func_00295080(Task **, void *, void *, void *, const s16 *, s32, s32, s32);
extern s32 audio_routes_all_report_state_0_or_5(s32);
extern void cleanup_audio_routes(s32);
extern void set_audio_route_gain(s32, f32);

static inline void play_sound(s32 number)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, number, NULL);
}

static inline void set_callback(Task *task, TaskCallback callback)
{
    task->callback = callback == NULL ? NULL : callback;
}

static inline Group *get_groups(void)
{
    if (D_004960D9[0] == 0)
        return D_0040D0D0;
    return D_0040CF80;
}

static inline s32 is_open(s32 group, s32 number)
{
    s32 item = get_groups()[group].item;

    if (item != -1)
        return D_0046A5B0.items[item];
    if (group == 0x28)
        return D_0046A5B0.cards & (1 << number);
    if (group == 0x29)
        return D_0046A5B0.extras[number];
    return 0;
}

static inline void open_item(Menu *menu, const s16 *commands)
{
    func_00295080(menu->tasks, &menu->models_64, &menu->models_68, &menu->models_6C, commands, 0x8000,
                  0x10000, 0x200000);
}

/* Lets the player pick a character in the voice menu. */
void func_002A1FA0(Task *task)
{
    s32 pressed = D_0058664E[D_0046A5D6[0]][0];
    s32 repeated = D_00586652[D_0046A5D6[0]][0] | D_005866B2[D_0046A5D6[0]][0];
    s32 group = g_mode_reset_word_0042846C->group;
    s32 next;
    s32 i;

    if (audio_routes_all_report_state_0_or_5(1))
        set_audio_route_gain(0, D_004960CC[0]);
    if (pressed & 0x1000) {
        play_sound(5);
        cleanup_audio_routes(1);
        set_audio_route_gain(0, D_004960CC[0]);
        for (i = 0; i < 8; i++) {
            if (g_mode_reset_word_0042846C->nodes[i] != NULL) {
                collect_render_node_graph(g_mode_reset_word_0042846C->nodes[i], 1);
                g_mode_reset_word_0042846C->nodes[i] = NULL;
            }
            if (g_mode_reset_word_0042846C->tasks[11 + i] != NULL) {
                retire_tcb_record(g_mode_reset_word_0042846C->tasks[11 + i]);
                g_mode_reset_word_0042846C->tasks[11 + i] = NULL;
            }
        }
        if (g_mode_reset_word_0042846C->random_task != NULL) {
            retire_tcb_record(g_mode_reset_word_0042846C->random_task);
            g_mode_reset_word_0042846C->random_task = NULL;
        }
        set_callback(task, func_002A29E0);
        return;
    }
    if ((pressed & 0x4000) || ((D_0058664E[D_0046A5D6[0]][0] | D_005866AE[D_0046A5D6[0]][0]) & 0x40)) {
        s16 commands[12] = {15, 12, -32759, -1, 16, 13, -32757, -1, 255, 0, 0, 0};

        if (get_groups()[group].item != -1 && !D_0046A5B0.items[get_groups()[group].item]) {
            play_sound(6);
            return;
        }
        open_item(g_mode_reset_word_0042846C, commands);
        play_sound(2);
        set_callback(task, func_002A19B0);
        return;
    }
    switch (repeated & 0xA0) {
    case 0x80:
        next = (group + 41) % 42;
        break;
    case 0x20:
        next = (group + 1) % 42;
        break;
    default:
        return;
    }
    play_sound(2);
    {
        s16 commands[8] = {17, 14, 43, -1, 255, 0, 0, 0};

        if (next == 0x29) {
            s32 number;

            commands[2] = 42;
            for (number = 0; number < get_groups()[next].count; number++) {
                if (is_open(next, number)) {
                    commands[2] = 41;
                    break;
                }
            }
        } else if (next == 0x28) {
            if (D_0046A5B0.cards == 0)
                commands[2] = 42;
        } else if (get_groups()[next].item != -1 && !D_0046A5B0.items[get_groups()[next].item]) {
            commands[2] = 42;
        }
        if (commands[2] != 43) {
            if (g_mode_reset_word_0042846C->random_task != NULL) {
                retire_tcb_record(g_mode_reset_word_0042846C->random_task);
                g_mode_reset_word_0042846C->random_task = NULL;
            }
        } else if (g_mode_reset_word_0042846C->random_task == NULL) {
            g_mode_reset_word_0042846C->random_task =
                register_tcb(func_002A15B0, 0, 0x8014, 2, 0x10000, D_004260C8);
        }
        open_item(g_mode_reset_word_0042846C, commands);
    }
    func_00294F90(g_mode_reset_word_0042846C->selector, 0.0f, 0.0f);
    if (!is_open(next, 0))
        func_00294F80(g_mode_reset_word_0042846C->selector, g_mode_reset_word_0042846C->unknown_C0);
    else
        func_00294F80(g_mode_reset_word_0042846C->selector, NULL);
    g_mode_reset_word_0042846C->group = next;
    g_mode_reset_word_0042846C->selected = 0;
}
