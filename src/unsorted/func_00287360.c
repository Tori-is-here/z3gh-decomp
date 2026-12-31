#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Loadout {
    s16 count;
    s16 items[7];
} Loadout;

typedef struct Row {
    u8 unknown_00[0x50];
    Loadout loadout;
} Row;

typedef struct Profile {
    u8 unknown_000[0x44];
    s16 decks[73][7];
    u8 unknown_442[4];
    u8 name[0x76A];
    Loadout loadout;
} Profile;

typedef struct Menu {
    u8 unknown_00[4];
    s8 character;
    u8 unknown_05;
    u8 flags;
    u8 unknown_07[5];
    u8 selected;
    u8 color;
    u8 unknown_0E[0x6A];
    Profile *profile;
} Menu;

typedef struct Panel {
    u8 selected;
    u8 mode;
    s8 state;
    u8 unknown_03;
    s8 side;
    u8 pads;
    s8 level;
    s8 previous_level;
    s8 next_state;
    u8 unknown_09[3];
    f32 time;
    Menu *menu;
} Panel;

typedef struct Task {
    u8 unknown_00[0x30];
    Panel *panel;
} Task;

typedef struct Selection {
    s32 count;
    s32 items[7];
} Selection;

typedef struct Choices {
    u8 unknown_0000[0x5E10];
    s8 levels[2];
    Loadout loadouts[2];
} Choices;

extern Choices D_00578830;
extern Row D_00400210[];
extern const s16 D_00422B30[];
extern f32 D_004960D0[];
extern s8 D_0046A5CF[], D_0046A5D3[];
extern u8 D_00543C32[], D_00543C34[];
extern u16 D_0058664E[], D_00586652[], D_005866B2[];
extern u16 D_00586706[], D_0058670A[], D_0058676A[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_00272000(Selection *, s32);
extern void func_00286430(Panel *);
extern void func_002866E0(Panel *);
extern void func_00286D90(Panel *);
extern void func_00287180();
extern void func_002871E0();
extern void func_00287240();
extern void func_002BC3E0(s32, Selection *, s32, s32);
extern void func_002BC660(s32, s32, s32, void *);
extern void func_002BD7D0(u64, u8);

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void copy_deck(Menu *menu, s32 side, s32 number)
{
    s16 *deck = menu->profile->decks[number];
    s32 i;

    D_00578830.loadouts[side].count = 0;
    for (i = 0; i < 7; i++) {
        D_00578830.loadouts[side].items[i] = deck[i];
        menu->profile->loadout.items[i] = deck[i];
        if (deck[i] != 0)
            D_00578830.loadouts[side].count++;
    }
    menu->profile->loadout.count = D_00578830.loadouts[side].count;
}

static inline void copy_default_deck(Menu *menu, s32 side, s16 character)
{
    Row *row = &D_00400210[character];
    s32 i;

    menu->profile->loadout.count = D_00578830.loadouts[side].count = row->loadout.count;
    for (i = 0; i < 7; i++)
        menu->profile->loadout.items[i] = D_00578830.loadouts[side].items[i] = row->loadout.items[i];
}

static inline void copy_items(Selection *selection, Menu *menu, s32 number)
{
    s32 i;

    for (i = 0; i < 7; i++)
        selection->items[i] = menu->profile->decks[number][i];
    selection->count = 7;
}

static inline s32 get_port(s32 pads)
{
    switch (pads) {
    case 3:
        return 2;
    case 2:
        return 1;
    case 1:
        return 0;
    default:
        return 2;
    }
}

void func_00287360(Task *task)
{
    Panel *panel = task->panel;
    Menu *menu = panel->menu;
    u16 repeated = 0;
    u16 pressed = 0;
    u16 pads = 0;
    s16 character;
    s32 side;
    s32 number;
    s32 window;
    u64 help;

    if (!(menu->flags & 8)) {
        if (panel->pads & 1) {
            pads |= 1;
            repeated |= (u16)(D_00586652[0] | D_005866B2[0]);
            pressed |= D_0058664E[0];
        }
        if (panel->pads & 2) {
            pads |= 2;
            repeated |= (u16)(D_0058670A[0] | D_0058676A[0]);
            pressed |= D_00586706[0];
        }
    }
    if (pressed & 1) {
        switch (panel->mode) {
        case 2:
            help = 0x0080004004040000;
            break;
        case 4:
        case 3:
            help = 0x0080004000040000;
            break;
        default:
            return;
        }
        func_002BD7D0(help, pads);
        repeated = 0;
        pressed = 0;
    }
    if (pressed & 0x4000) {
        play_sound(3);
        switch (panel->selected) {
        case 0:
        case 1:
            func_00286D90(panel);
            side = panel->side;
            number = menu->character;
            D_00543C32[side] = menu->selected;
            D_00543C34[side] = menu->color;
            character = D_00422B30[number];
            D_0046A5CF[side] = character;
            D_0046A5D3[side] = panel->selected;
            D_00578830.levels[side] = panel->level;
            if (panel->selected == 0)
                copy_default_deck(menu, side, character);
            else
                copy_deck(menu, side, number);
            panel->time = 30.0f;
            panel->state = 4;
            panel->next_state = 3;
            set_task_callback(task, func_002871E0);
            break;
        case 2: {
            Selection selection;

            window = panel->side ? 2 : 1;
            number = menu->character;
            func_002BC660(window, get_port(panel->pads), number, menu->profile->name);
            copy_items(&selection, menu, number);
            func_00272000(&selection, 0xF0);
            func_002BC3E0(window, &selection, 0, 0);
            panel->state = 3;
            set_task_callback(task, func_00287240);
            break;
        }
        }
    } else if (pressed & 0x1000) {
        play_sound(5);
        func_00286D90(panel);
        panel->time = 30.0f;
        panel->state = 4;
        panel->next_state = 4;
        set_task_callback(task, func_00287180);
    } else if (repeated & 0x40) {
        play_sound(2);
        if (panel->selected < 2)
            panel->selected++;
        else
            panel->selected = 0;
    } else if (repeated & 0x10) {
        play_sound(2);
        if (panel->selected > 0)
            panel->selected--;
        else
            panel->selected = 2;
    } else if (panel->mode == 2) {
        if (repeated & 0x80) {
            play_sound(2);
            if (panel->level > 1)
                panel->level--;
        } else if (repeated & 0x20) {
            play_sound(2);
            if (panel->level < 7)
                panel->level++;
        }
    }
    menu->selected = panel->selected;
    if (panel->level != panel->previous_level)
        func_00286430(panel);
    func_002866E0(panel);
}
