#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Selection {
    s32 count;
    s32 actions[7];
} Selection;

typedef struct Page {
    s32 first;
    s32 cursor;
    s16 actions[9];
    s16 count;
} Page;

typedef struct Animation {
    s32 kind;
    s32 unknown_04;
    s32 frame;
    s32 unknown_0C;
    s32 label;
    u8 unknown_14[0x1C];
} Animation;

typedef struct Menu {
    u8 unknown_000[0xC];
    s32 state;
    s32 mode;
    s32 is_closing;
    s32 player;
    s32 character;
    s32 cost;
    s32 page;
    s32 unknown_028;
    u8 *owned;
    s32 equipped[7];
    Page pages[4];
    Selection selection;
    Animation animations[5];
} Menu;

typedef struct Scene {
    u8 unknown_000[0x28];
    s32 is_versus;
    u8 unknown_02C[4];
    s32 message;
    s16 is_changed[2];
    s32 help;
    u8 unknown_03C[8];
    Menu menus[2];
    s32 is_busy;
} Scene;

typedef struct Work {
    s32 index;
    void (*next)();
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work work;
} Task;

typedef struct Action {
    s64 users;
    u8 cost;
    u8 unknown_09[0x1F];
} Action;

typedef struct Pad {
    u16 buttons;
    u8 unknown_02[0xB6];
} Pad;

extern Scene *g_mode_reset_word_004284C8;
extern Action g_character_action_metadata_records[];
extern f32 D_004960D0[];
extern Pad D_0058664E[], D_00586652[], D_005866B2[];
extern Pad D_00586706[], D_0058670A[], D_0058676A[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_00289150(s32);
extern void func_00289280(s32, s32, s32, s32);
extern s32 func_002B82E0(Menu *);
extern s32 func_002B8AA0(Menu *);
extern s32 func_002B8C90(Menu *);
extern void func_002B9320(Menu *);
extern void func_002BA280();
extern void func_002BA2D0();
extern void func_002BB170();
extern void func_002BB200();
extern void func_002BB300();
extern void func_002BD7D0(u64, u8);
extern void set_scene_runtime_mode_selection(s32);

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline s32 selected_action(Menu *menu)
{
    s32 i;
    s32 total;
    s32 j;
    Selection *selection = &menu->selection;

    for (i = 0; i < selection->count; i++) {
        Selection *list = &menu->selection;

        total = 0;
        for (j = 0; j < selection->count; j++) {
            if (j > i)
                break;
            total += g_character_action_metadata_records[list->actions[j]].cost & 7;
        }
        if (menu->cost == total)
            return selection->actions[i];
    }
    return -1;
}

static inline s32 is_free(Menu *menu, s32 action)
{
    s32 i;

    for (i = 0; i < 7; i++) {
        if (menu->equipped[i] <= 0)
            break;
        if (menu->equipped[i] == action)
            return 0;
    }
    return 1;
}

static inline void set_animation(Animation *animation, s32 kind, s32 frame)
{
    animation->kind = kind;
    animation->frame = frame;
}

void func_002BB340(Task *task);

static inline void show_message(Task *task, Work *work)
{
    set_scene_runtime_mode_selection(g_mode_reset_word_004284C8->message);
    work->next = func_002BB340;
    set_task_callback(task, func_002BA280);
}

static inline void show_list(Menu *menu)
{
    Animation *animation;

    switch (menu->mode) {
    case 0:
        menu->animations[1].kind = 0;
        menu->animations[1].frame = 0;
        menu->animations[1].label = g_mode_reset_word_004284C8->is_versus == 0 ? 4 : 5;
        animation = &menu->animations[1];
        break;
    case 1:
        menu->animations[1].kind = 0;
        menu->animations[1].label = 4;
        menu->animations[1].frame = 0;
        animation = &menu->animations[1];
        break;
    case 2:
        menu->animations[1].kind = 2;
        menu->animations[1].label = 5;
        menu->animations[1].frame = 0;
        animation = &menu->animations[1];
        break;
    }
    animation->unknown_0C = 0;
}

static inline void show_arrows(Menu *menu)
{
    Page *page = &menu->pages[menu->page];
    Animation *animation = &menu->animations[3];

    if (page->first > 0) {
        animation->kind = 11;
        animation->frame = 0;
    } else {
        animation->kind = 15;
        animation->frame = 10000;
    }
    animation = &menu->animations[4];
    if (page->first + 9 < page->count) {
        animation->kind = 12;
        animation->frame = 0;
    } else {
        animation->kind = 16;
        animation->frame = 10000;
    }
}

void func_002BB340(Task *task)
{
    Work *work;
    Menu *menu;
    u32 pressed;
    u32 repeated;
    s32 players;
    s32 player;
    s32 action;

    if (g_mode_reset_word_004284C8->is_busy)
        return;
    work = &task->work;
    menu = &g_mode_reset_word_004284C8->menus[work->index];
    player = menu->player;
    if (player == 2) {
        repeated =
            D_00586652[0].buttons | D_005866B2[0].buttons | (D_0058670A[0].buttons | D_0058676A[0].buttons);
        pressed = D_0058664E[0].buttons | D_00586706[0].buttons;
        players = 3;
    } else {
        repeated = D_00586652[player].buttons | D_005866B2[player].buttons;
        pressed = D_0058664E[player].buttons;
        players = 1 << player;
    }
    if (pressed & 0x1000) {
        if (menu->is_closing) {
            play_sound(5);
            menu->state = 4;
            set_task_callback(task, func_002BB300);
        } else {
            switch (menu->mode) {
            case 0:
                set_animation(&menu->animations[0], 22, 0);
                break;
            case 1:
                set_animation(&menu->animations[0], 20, 0);
                break;
            case 2:
                set_animation(&menu->animations[0], 22, 0);
                break;
            }
            play_sound(17);
            menu->state = 8;
            set_task_callback(task, func_002BB200);
        }
        return;
    }
    if (pressed & 1) {
        u64 help = 0x0080084000080000;

        if (menu->mode == 0)
            help |= 0x0000400000000000;
        func_002BD7D0(help, players);
        repeated = 0;
        pressed = 0;
    }
    if ((pressed & 0x8000) && menu->mode == 0) {
        action = selected_action(menu);
        if (action > 0 && action < 0x253) {
            func_00289280(g_mode_reset_word_004284C8->help + 0x20, action, 0, 0x11403000);
            func_00289150(0);
            work->next = func_002BB340;
            set_task_callback(task, func_002BA2D0);
        }
        return;
    }
    if (pressed & 0x2000) {
        if (selected_action(menu) < 0) {
            play_sound(6);
        } else {
            if (func_002B82E0(menu)) {
                play_sound(5);
                g_mode_reset_word_004284C8->is_changed[work->index] = 1;
            } else {
                show_message(task, work);
            }
        }
        return;
    }
    if (pressed & 0x4000) {
        if (!is_free(menu, selected_action(menu))) {
            g_mode_reset_word_004284C8->message = 4;
            show_message(task, work);
            return;
        } else {
            func_002B9320(menu);
            play_sound(21);
            show_list(menu);
            show_arrows(menu);
            menu->state = 6;
            set_task_callback(task, func_002BB170);
            return;
        }
    } else
        switch (repeated & 0x50) {
        case 0x10:
            if (func_002B8C90(menu)) {
                play_sound(2);
                menu->animations[2].frame = 0;
            }
            break;
        case 0x40:
            if (func_002B8AA0(menu)) {
                play_sound(2);
                menu->animations[2].frame = 0;
            }
            break;
        }
}
