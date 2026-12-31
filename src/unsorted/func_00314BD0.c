#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Node Node;

typedef struct Save {
    u8 unknown_0000[0x90];
    u64 characters;
    u8 unknown_0098[0xC];
    u16 stages;
    s8 flags[3];
    u8 unknown_00A9[0xD617];
} Save;

typedef struct Pad {
    u8 unknown_00[0xE];
    u16 pressed;
    u8 unknown_10[0xA8];
} Pad;

typedef struct MenuState {
    u8 unknown_00[6];
    u8 flags;
} MenuState;

typedef struct Menu {
    u8 unknown_00[0x30];
    MenuState *state;
} Menu;

typedef struct Menus {
    Menu *character;
    Menu *stage;
} Menus;

typedef struct Owner {
    u8 unknown_00[0x30];
    Menus menus;
} Owner;

typedef struct Work {
    s32 unknown_00;
    u8 *textures;
    Owner *owners[2];
    u8 state;
    u8 active[2];
    u8 unknown_13;
    Node *node;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work *work;
} Task;

typedef struct Settings {
    u8 unknown_00[0xE];
    u8 sides[2];
} Settings;

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern s32 D_004283D8[2];
extern u64 D_0046A5B8[];
extern s32 D_0046A5C0[];
extern s8 D_0046A5C4[], D_0046A5C5[], D_0046A5C6[];
extern f32 D_004960D0[];
extern Settings D_00543C20;
extern Save D_00543C90[2];
extern Pad g_pads[2];
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_001F3600(s32, s32);
extern void func_001F3620(s32, s32);
extern void func_00282270(void *, s64);
extern s8 func_00282AE0(void *);
extern s8 func_00282AF0(void *);
extern void func_00282B00(void *, s8);
extern void func_00282B60(void *);
extern void func_00294360(void);
extern void func_002F08C0(void);
extern void func_003149E0();
extern void func_00314A70();
extern s16 func_00318E10(void *);
extern void func_00318E40(void *, s16);
extern void func_00318FC0(void *);
extern void set_resource_translation_context(u8 *, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_node(s64 value)
{
    Node *node = (Node *)(s32)value;

    if (node != NULL) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
    }
}

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void merge_saves(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((D_004283D8[i] & 0x7FFF) == 4) {
            D_0046A5B8[0] |= D_00543C90[i].characters;
            D_0046A5C0[0] |= D_00543C90[i].stages;
            D_0046A5C4[0] |= D_00543C90[i].flags[0];
            D_0046A5C5[0] |= D_00543C90[i].flags[1];
            D_0046A5C6[0] |= D_00543C90[i].flags[2];
        }
    }
}

static inline void draw_panel(u8 *textures, Node *node)
{
    use_textures(textures, 0x2000);
    draw_node((s32)node);
}

void func_00314BD0(Task *task)
{
    Work *work = task->work;
    u16 is_cancelled = 0;
    s32 unused[1] = {0};
    s32 side;

    draw_panel(work->textures, work->node);
    for (side = 0; side < 2; side++) {
        Menus *menus = &work->owners[side]->menus;

        merge_saves();
        func_00282270(menus->character, D_0046A5B8[0]);
        if (g_pads[side].pressed & 0x1000) {
            if (menus->character != NULL) {
                switch (func_00282AF0(menus->character)) {
                case 4:
                    is_cancelled = 1;
                    play_sound(5);
                    break;
                case 5:
                    if (func_00282AE0(menus->character) == 1) {
                        menus->character->state->flags &= ~8;
                        work->active[side] = 0;
                        func_00282B00(menus->character, 4);
                        play_sound(5);
                    }
                    break;
                }
            }
            if (menus->stage != NULL) {
                switch (func_00318E10(menus->stage)) {
                case 1:
                    work->active[side] = 0;
                    func_00318E40(menus->stage, 4);
                    play_sound(5);
                    break;
                case -1:
                    is_cancelled = 1;
                    break;
                }
            }
        }
    }
    if (is_cancelled) {
        Settings *settings = &D_00543C20;
        s32 i;

        for (i = 0; i < 2; i++) {
            Menus *menus = &work->owners[i]->menus;

            if (menus->character != NULL)
                func_00282B60(menus->character);
            if (menus->stage != NULL)
                func_00318FC0(menus->stage);
            settings->sides[i] = i;
        }
        func_00294360();
        work->state = 2;
        func_001F3620(0x17, 1);
        func_001F3600(0xA, 0);
        set_task_callback(task, func_003149E0);
        return;
    }
    for (side = 0; side < 2; side++) {
        if (!work->active[side])
            return;
    }
    func_002F08C0();
    set_task_callback(task, func_00314A70);
}
