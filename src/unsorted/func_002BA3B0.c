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
    u8 cost : 3;
    u8 unknown_08 : 5;
    u8 unknown_09;
    u8 page : 2;
    u8 unknown_0A : 6;
    u8 unknown_0B[0x1D];
} Action;

typedef struct Cost {
    u8 cost : 3;
    u8 unknown_00 : 5;
    u8 unknown_01[0x27];
} Cost;

typedef struct Pad {
    u16 buttons;
    u8 unknown_02[0xB6];
} Pad;

extern Scene *g_mode_reset_word_004284C8;
extern Action g_character_action_metadata_records[];
extern f32 D_004960D0[];
extern Cost D_00496128[];
extern Pad D_0058664E[], D_00586652[], D_005866B2[];
extern Pad D_00586706[], D_0058670A[], D_0058676A[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_00289150(s32);
extern void func_00289280(s32, s32, s32, s32);
extern s32 func_002B86B0(Menu *, s32);
extern s32 func_002B8D60(Menu *, s32);
extern s32 func_002B9210(Menu *);
extern void func_002BA280();
extern void func_002BA2D0();
extern void func_002BA320();
extern void func_002BD7D0(u64, u8);
extern void set_scene_runtime_mode_selection(s32);

static void func_002B90D0(Menu *menu, s32 number)
{
    s32 i;
    s32 count;
    s32 position;
    Action *action = &g_character_action_metadata_records[1];
    s64 user;
    u8 *owned;
    Page *list;
    s32 page;

    if (number > 0)
        menu->page = g_character_action_metadata_records[number].page;
    page = menu->page;
    user = (s64)1 << menu->character;
    list = &menu->pages[page];
    owned = menu->owned + 1;
    position = 0;
    count = 0;
    for (i = 1; i < 0x253; i++, action++, owned++) {
        if (i == number)
            position = count;
        if ((action->users & user) && action->page == page && action->cost != 0 && *owned > 0)
            count++;
    }
    list->count = count;
    if (count < 9) {
        list->first = 0;
        list->cursor = position;
    } else if (position - list->first < 9) {
        list->cursor = position - list->first;
    } else {
        if (position + 9 < count) {
            list->first = position;
            list->cursor = 0;
        } else {
            list->first = count - 9;
            list->cursor = list->first - position;
        }
    }
}

static void func_002B9320(Menu *menu)
{
    Action *action = &g_character_action_metadata_records[1];
    u8 *owned = menu->owned + 1;
    s64 user = (s64)1 << menu->character;
    s32 page = menu->page;
    Page *list = &menu->pages[page];
    s16 *actions = list->actions;
    s32 i;
    s32 skipped = 0;
    s32 count = 0;

    for (i = 1; i < 0x253; i++, action++, owned++) {
        if ((action->users & user) && action->page == page && action->cost != 0 && *owned > 0) {
            if (skipped < list->first) {
                skipped++;
                continue;
            }
            if (count < 9)
                actions[count] = i;
            count++;
        }
    }
    list->count = list->first + count;
    for (; count < 9; count++)
        actions[count] = -1;
}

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
            total += g_character_action_metadata_records[list->actions[j]].cost;
        }
        if (menu->cost == total)
            return selection->actions[i];
    }
    return -1;
}

void func_002BA3B0(Task *task);

static inline void show_message(Task *task, Work *work)
{
    set_scene_runtime_mode_selection(g_mode_reset_word_004284C8->message);
    work->next = func_002BA3B0;
    set_task_callback(task, func_002BA280);
}

static inline void set_animation(Menu *menu, s32 index, s32 kind)
{
    Animation *animation = &menu->animations[index];

    if (animation->kind != kind) {
        animation->kind = kind;
        animation->frame = 0;
    }
}

static inline void show_moved_up(Menu *menu, Page *page, s32 first)
{
    if (first != page->first) {
        if (page->first == 0) {
            set_animation(menu, 3, 15);
        }
        if (page->first + 9 < page->count)
            set_animation(menu, 4, 12);
    }
    play_sound(2);
}

static inline void show_moved_down(Menu *menu, Page *page, s32 first)
{
    if (first != page->first) {
        if (page->first > 0) {
            set_animation(menu, 3, 11);
        }
        if (page->first + 9 >= page->count)
            set_animation(menu, 4, 16);
    }
    play_sound(2);
}

static inline void show_page(Menu *menu)
{
    Page *page;

    func_002B9320(menu);
    page = &menu->pages[menu->page];
    if (page->first > 0) {
        set_animation(menu, 3, 11);
    } else {
        set_animation(menu, 3, 15);
    }
    if (page->first + 9 >= page->count) {
        set_animation(menu, 4, 16);
    } else {
        set_animation(menu, 4, 12);
    }
}

static inline s32 add_action(Menu *menu, s32 action)
{
    Selection *selection = &menu->selection;

    switch (func_002B8D60(menu, action)) {
    case 0:
        selection->actions[selection->count++] = action;
        menu->cost += D_00496128[action].cost;
        if (menu->cost >= 8)
            menu->cost = 7;
        return 1;
    case 1:
        g_mode_reset_word_004284C8->message = 0;
        break;
    case 2:
        g_mode_reset_word_004284C8->message = 1;
        break;
    case 3:
        g_mode_reset_word_004284C8->message = 2;
        break;
    }
    return 0;
}

static inline void show_result(Task *task, Work *work, Menu *menu, s32 is_done)
{
    if (is_done) {
        play_sound(16);
        g_mode_reset_word_004284C8->is_changed[work->index] = 1;
    } else if (menu->mode == 0) {
        show_message(task, work);
    } else {
        play_sound(6);
    }
}

void func_002BA3B0(Task *task)
{
    Work *work;
    Menu *menu;
    Page *page;
    u32 pressed;
    u32 repeated;
    s32 players;
    s32 player;
    s32 action;
    s32 first;
    s32 position;
    s32 limit;
    s32 is_done;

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
        switch (menu->mode) {
        case 0:
            menu->animations[1].kind = 1;
            menu->animations[1].frame = 0;
            break;
        case 1:
            menu->animations[1].kind = 1;
            menu->animations[1].frame = 0;
            break;
        case 2:
            menu->animations[1].kind = 3;
            menu->animations[1].frame = 0;
            break;
        }
        play_sound(22);
        set_task_callback(task, func_002BA320);
        return;
    }
    if ((pressed & 0x8000) && menu->mode == 0) {
        page = &menu->pages[menu->page];
        action = page->actions[page->cursor];
        if (action > 0 && action < 0x253) {
            func_00289280(g_mode_reset_word_004284C8->help + 0x20, action, 0, 0x11403000);
            func_00289150(0);
            work->next = func_002BA3B0;
            set_task_callback(task, func_002BA2D0);
        }
        return;
    }
    page = &menu->pages[menu->page];
    first = page->first;
    if (repeated & 0x400) {
        position = page->cursor + first;
        if (position < 9) {
            page->cursor = 0;
            page->first = 0;
        } else if (first >= 9) {
            page->first -= 9;
        } else {
            page->cursor -= 9 - first;
            page->first = 0;
        }
        func_002B9320(menu);
        func_002B90D0(menu, page->actions[page->cursor]);
        if (page->cursor + page->first != position)
            show_moved_up(menu, page, first);
        return;
    }
    if (repeated & 0x800) {
        if (func_002B9210(menu))
            show_moved_down(menu, page, first);
        return;
    }
    switch (repeated & 0xF0) {
    case 0x10:
        position = page->cursor;
        if (--page->cursor < 0) {
            page->cursor = 0;
            if (--page->first < 0) {
                page->first = 0;
            } else {
                position = -1;
                func_002B9320(menu);
            }
        }
        func_002B90D0(menu, page->actions[page->cursor]);
        if (page->cursor != position)
            show_moved_up(menu, page, first);
        return;
    case 0x40:
        position = page->cursor;
        limit = page->count;
        if (limit >= 9)
            limit = 9;
        if (++page->cursor >= limit) {
            page->cursor = limit - 1;
            if (page->first + 9 < page->count) {
                page->first++;
                position = -1;
                func_002B9320(menu);
            }
        }
        func_002B90D0(menu, page->actions[page->cursor]);
        if (page->cursor != position)
            show_moved_down(menu, page, first);
        return;
    case 0x80:
        if (--menu->page < 0)
            menu->page = 2;
        play_sound(2);
        show_page(menu);
        return;
    case 0x20:
        if (++menu->page >= 3)
            menu->page = 0;
        play_sound(2);
        show_page(menu);
        return;
    default:
        if (pressed & 0x4000) {
            action = page->actions[page->cursor];
            if (action < 0) {
                play_sound(6);
            } else if (selected_action(menu) > 0) {
                is_done = func_002B86B0(menu, action);
                show_result(task, work, menu, is_done);
            } else {
                is_done = add_action(menu, action);
                show_result(task, work, menu, is_done);
            }
            return;
        }
        if (pressed & 1) {
            u64 help;

            play_sound(3);
            help = 0x0080008008080000;
            if (menu->mode == 0)
                help |= 0x0000400000000000;
            func_002BD7D0(help, players);
        }
        return;
    }
}
