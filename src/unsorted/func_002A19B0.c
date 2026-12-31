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

typedef struct Parameters {
    s32 unknown_00, unknown_04, unknown_08, unknown_0C, unknown_10, unknown_14, unknown_18, unknown_1C;
    s32 unknown_20;
    u16 unknown_24;
} Parameters;

typedef struct Menu {
    u8 unknown_00[0x10];
    Task *tasks[18];
    Task *selector;
    s32 unknown_5C;
    Task *task;
    void *models_64;
    void *models_68;
    void *models_6C;
    u8 unknown_70[0x44];
    s32 group;
    s32 selected;
    s32 unknown_BC;
    u8 unknown_C0[16];
    s32 slot;
    s32 unknown_D4;
} Menu;

extern Menu *g_mode_reset_word_0042846C;
extern s8 D_0046A5D6[], D_004960D9[];
extern u16 D_0058664E[][0x5C], D_00586652[][0x5C], D_005866AE[][0x5C], D_005866B2[][0x5C];
extern Group D_0040CF80[], D_0040D0D0[];
extern const char **D_0040D220[];
extern s32 D_0042795C;
extern s32 D_0049556C[];
extern u8 D_00495599[], D_004957D6[];
extern f32 D_004960CC[], D_004960D0[], D_004960D4[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_00145200(s32, s32, f32);
extern void func_00294F80(Task *, void *);
extern void func_00294F90(Task *, f32, f32);
extern void func_00295080(Task **, void *, void *, void *, const s16 *, s32, s32, s32);
extern void func_002A1730(Task *);
extern void func_002A1FA0(Task *);
extern s32 audio_routes_all_report_state_0_or_5(s32);
extern void cleanup_audio_routes(s32);
extern s32 create_sofdec_playback_slot(Parameters *);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern void set_sofdec_playback_path(s32, const char *, s32, s32);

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
        return D_00495599[item];
    if (group == 0x28)
        return D_0049556C[0] & (1 << number);
    if (group == 0x29)
        return D_004957D6[number];
    return 0;
}

void func_002A19B0(Task *task)
{
    s32 pressed = D_0058664E[D_0046A5D6[0]][0];
    s32 repeated = D_00586652[D_0046A5D6[0]][0] | D_005866B2[D_0046A5D6[0]][0];
    s32 selected = g_mode_reset_word_0042846C->selected;
    s32 group = g_mode_reset_word_0042846C->group;
    s32 count = get_groups()[group].count;
    s32 next;

    if (audio_routes_all_report_state_0_or_5(1))
        set_audio_route_gain(0, D_004960CC[0]);
    if ((pressed & 0x1000) || ((D_0058664E[D_0046A5D6[0]][0] | D_005866AE[D_0046A5D6[0]][0]) & 0x10)) {
        s16 commands[12] = {15, 12, -32760, -1, 16, 13, -32758, -1, 255, 0, 0, 0};

        func_00295080(g_mode_reset_word_0042846C->tasks, &g_mode_reset_word_0042846C->models_64,
                      &g_mode_reset_word_0042846C->models_68, &g_mode_reset_word_0042846C->models_6C,
                      commands, 0x8000, 0x10000, 0x200000);
        play_sound(2);
        set_callback(task, func_002A1FA0);
        return;
    }
    if (pressed & 0x4000) {
        if (!is_open(group, selected)) {
            play_sound(6);
            return;
        }
        if (group != 0x29) {
            set_audio_route_gain(0, 0.5f * D_004960CC[0]);
            set_audio_route_gain(1, D_004960D4[0]);
            set_audio_route_state(1, 0);
            request_audio_resource_on_route(1, (u32)D_0040D220[group][selected], 0);
            return;
        }
        cleanup_audio_routes(0);
        cleanup_audio_routes(1);
        if (g_mode_reset_word_0042846C->slot < 0) {
            Parameters parameters = {17, -1, 1, 0xA00000, 512, 512, 3, -1, D_0042795C, 0};

            g_mode_reset_word_0042846C->slot = create_sofdec_playback_slot(&parameters);
        }
        g_mode_reset_word_0042846C->unknown_D4 = 0;
        set_sofdec_playback_path(g_mode_reset_word_0042846C->slot, D_0040D220[group][selected], 1, -1);
        set_callback(task, func_002A1730);
        return;
    }
    switch (repeated & 0xA0) {
    case 0x80:
        next = (selected - 1 + count) % count;
        break;
    case 0x20:
        next = (selected + 1) % count;
        break;
    default:
        return;
    }
    play_sound(2);
    func_00294F90(g_mode_reset_word_0042846C->selector, next, 0.0f);
    if (!is_open(group, next))
        func_00294F80(g_mode_reset_word_0042846C->selector, g_mode_reset_word_0042846C->unknown_C0);
    else
        func_00294F80(g_mode_reset_word_0042846C->selector, NULL);
    g_mode_reset_word_0042846C->selected = next;
}
