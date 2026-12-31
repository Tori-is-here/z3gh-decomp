#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Entry {
    u16 number;
    u8 level;
    u8 levels[7];
    u16 items[7];
    s32 experience;
    s32 unknown_1C;
} Entry;

typedef struct Table {
    u8 unknown_0000[0x3048];
    Entry entries[30];
} Table;

typedef struct Menu {
    s16 phase;
    s16 is_chosen;
    s16 next_phase;
    s16 unknown_06;
    s16 page;
    s16 level;
    s16 count;
    s16 save_count;
    u8 unknown_10[8];
    s16 delay;
    u8 unknown_1A[0xE];
    s32 experience;
    s16 number;
    s16 costume;
    s8 own_level;
    s8 levels[7];
    s16 items[7];
    u8 unknown_46[0x12];
    void *transfer;
    void *dialog;
    u8 unknown_60[0x1E8];
    Table *table;
} Menu;

typedef struct Task {
    u8 unknown_00[0x1C];
    void (*callback)(struct Task *);
    u8 unknown_20[0x10];
    Menu *menu;
} Task;

typedef struct Fighter {
    f32 position[4];
    s16 model;
    s16 costume;
    s16 unknown_14;
    s16 unknown_16;
    s16 unknown_18;
    s16 unknown_1A;
    s16 aura;
    s16 unknown_1E;
    s16 unknown_20;
    s32 health;
    s32 max_health;
    s32 unknown_2C;
    s32 ki;
    s16 item_count;
    s16 items[7];
    s16 attack;
    s16 guard;
    s16 arts;
    s16 energy;
    s16 ability;
} Fighter;

extern u16 D_0058664E[], D_005866AE[], D_00586652[], D_005866B2[];
extern u16 D_00586706[], D_00586766[], D_0058670A[], D_0058676A[];
extern s8 D_0046A5D6[];
extern f32 D_004960D0[];
extern s16 D_0057E690[];
extern const s16 D_00422B80[], D_00422B30[];
extern u16 D_00495B92[];
extern const u16 D_00411100[], D_00411130[], D_00411160[], D_00411190[];
extern const u16 D_004111C0[], D_004111F0[], D_00411220[];
extern u8 D_0057E6D0[];
extern s32 D_0057E7D0[], D_004C71A0[], D_004C71A4[];
extern s16 D_0057E7F4[], D_00578812[];
extern void func_00145040(s32, s32, s32, s32 *);
extern void func_00145200(s32, s32, f32);
extern void func_002B09D0(s32);
extern void func_002BD7D0(u64, u8);
extern void func_002F7460(Menu *, s32);
extern void func_002F81B0(Menu *);
extern void func_002F83F0(Menu *);
extern void func_002F8710(Menu *);
extern s16 func_002F8CD0(Menu *, void *);
extern void func_002F8F40(Menu *);
extern void func_002F90E0(Menu *);
extern void func_002F91C0(Menu *);
extern void func_002F9440(Menu *);
extern s16 func_002F96C0(Menu *, s16, s16, s16, u16);
extern void func_002F9900(Task *);
extern void func_002F9940(Task *);
extern void func_002F9A40(Task *);
extern void func_002F9B80(Task *);
extern void *func_002FD030(void);
extern void *func_002FF8B0(s32);

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void set_own_fighter(Menu *menu)
{
    Fighter *fighter;
    s16 count;
    s32 i;

    D_0057E7D0[0] = -1;
    fighter = (Fighter *)D_0057E6D0;
    fighter->position[0] = 15.0f;
    fighter->position[1] = 0.0f;
    fighter->position[2] = 0.0f;
    fighter->position[3] = 1.0f;
    fighter->model = D_00422B30[menu->number];
    fighter->costume = menu->costume;
    fighter->unknown_14 = 0;
    fighter->unknown_16 = 0;
    fighter->unknown_18 = 8;
    fighter->unknown_1A = -1;
    fighter->aura = D_00411220[menu->levels[6]];
    fighter->unknown_1E = 1;
    fighter->unknown_20 = 0;
    fighter->health = D_00411100[menu->levels[0]] + 3000;
    fighter->max_health = D_00411100[menu->levels[0]] + 3000;
    fighter->unknown_2C = -1;
    fighter->ki = 7000;
    count = 0;
    for (i = 0; i < 7; i++) {
        if ((fighter->items[i] = menu->items[i]) != 0)
            count++;
    }
    fighter->item_count = count;
    fighter->attack = D_00411160[menu->levels[2]];
    fighter->guard = D_00411190[menu->levels[3]];
    fighter->arts = D_004111C0[menu->levels[4]];
    fighter->energy = D_00411130[menu->levels[1]];
    fighter->ability = D_004111F0[menu->levels[5]];
    D_004C71A0[0] = menu->experience;
    D_004C71A4[0] = menu->own_level;
}

static inline void set_saved_fighter(Menu *menu, s16 number)
{
    Fighter *fighter;
    Entry *entry;
    s16 count;
    s32 i;

    func_002B09D0(number);
    D_0057E7D0[0] = 2770;
    fighter = (Fighter *)D_0057E6D0;
    entry = &menu->table->entries[number];
    fighter->position[0] = 15.0f;
    fighter->position[1] = 0.0f;
    fighter->position[2] = 0.0f;
    fighter->position[3] = 1.0f;
    fighter->model = D_00422B30[entry->number];
    fighter->costume = 0;
    if (entry->number == 34)
        fighter->unknown_14 = 1;
    else
        fighter->unknown_14 = 0;
    fighter->unknown_16 = 0;
    fighter->unknown_18 = 8;
    fighter->unknown_1A = -1;
    fighter->aura = D_00411220[entry->levels[6]];
    fighter->unknown_1E = 1;
    fighter->unknown_20 = 0;
    fighter->health = D_00411100[entry->levels[0]] + 3000;
    fighter->max_health = D_00411100[entry->levels[0]] + 3000;
    fighter->unknown_2C = -1;
    fighter->ki = 7000;
    count = 0;
    for (i = 0; i < 7; i++) {
        if ((fighter->items[i] = entry->items[i]) != 0)
            count++;
    }
    fighter->item_count = count;
    fighter->attack = D_00411160[entry->levels[2]];
    fighter->guard = D_00411190[entry->levels[3]];
    fighter->arts = D_004111C0[entry->levels[4]];
    fighter->energy = D_00411130[entry->levels[1]];
    fighter->ability = D_004111F0[entry->levels[5]];
    D_004C71A0[0] = entry->experience;
    D_004C71A4[0] = entry->level;
    D_0057E7F4[0] = (number >> 1) + 1000;
}

static inline void choose_fighter(Task *task)
{
    Menu *menu = task->menu;

    menu->phase = 4;
    menu->is_chosen = 1;
    menu->next_phase = 3;
    set_task_callback(task, func_002F9900);
}

static inline void open_dialog(Task *task, s32 kind, void (*callback)(Task *))
{
    Menu *menu = task->menu;

    menu->dialog = func_002FF8B0(kind);
    set_task_callback(task, callback);
}

static inline void open_save(Task *task)
{
    Menu *menu = task->menu;

    if (menu->save_count < 30) {
        menu->transfer = func_002FD030();
        set_task_callback(task, func_002F9B80);
    } else {
        menu->dialog = func_002FF8B0(2);
        set_task_callback(task, func_002F9940);
    }
}

/* Handles the buttons on the screen that chooses a saved fighter. */
void func_002F9CC0(Task *task)
{
    u16 repeated = 0;
    u16 pressed = 0;
    u16 any = 0;
    u8 players = 0;
    Menu *menu = task->menu;

    if (D_0046A5D6[0] == 0) {
        pressed |= D_0058664E[0];
        any |= (u16)(D_0058664E[0] | D_005866AE[0]);
        repeated |= (u16)(D_00586652[0] | D_005866B2[0]);
        players |= 1;
    } else {
        pressed |= D_00586706[0];
        any |= (u16)(D_00586706[0] | D_00586766[0]);
        repeated |= (u16)(D_0058670A[0] | D_0058676A[0]);
        players |= 2;
    }
    switch (menu->page) {
    case 0:
        if (menu->count == 0 && (pressed & 0x4000)) {
            play_sound(6);
            pressed &= ~0x4000;
        }
        break;
    case 1:
        if (menu->save_count == 0 && (pressed & 0x6000)) {
            play_sound(6);
            pressed &= ~0x6000;
        }
        break;
    }
    if (pressed & 1) {
        func_002BD7D0(menu->page == 0 ? 0x0280004000040004UL : 0x0280204000040404UL, players);
        repeated = 0;
        pressed = 0;
        any = 0;
    }
    if (pressed & 0x4000) {
        s16 number;

        play_sound(3);
        number =
            func_002F96C0(menu, D_00422B80[D_0057E690[0]], menu->level - 30, menu->own_level, D_00495B92[0]);
        if (number < 0)
            set_own_fighter(menu);
        else
            set_saved_fighter(menu, number);
        choose_fighter(task);
    } else if (pressed & 0x1000) {
        play_sound(5);
        menu->phase = 4;
        menu->is_chosen = 0;
        menu->next_phase = 3;
    } else if (repeated & 0xF0) {
        if (menu->page == 0)
            func_002F9440(menu);
        else
            func_002F91C0(menu);
    } else if (any & 0xC00) {
        play_sound(2);
        if (menu->page != 0) {
            menu->page = 0;
            func_002F90E0(menu);
            func_002F83F0(menu);
            menu->delay = 4;
        } else {
            menu->page = 1;
            func_002F8CD0(menu, 0);
            func_002F8F40(menu);
            func_002F81B0(menu);
            menu->delay = 4;
        }
        D_00578812[0] = menu->page + 1;
    } else if (menu->page != 0) {
        if (pressed & 8) {
            play_sound(3);
            open_save(task);
        } else if (pressed & 0x2000) {
            play_sound(3);
            open_dialog(task, 0, func_002F9A40);
        }
    }
    func_002F8710(menu);
    func_002F7460(menu, 1);
}
