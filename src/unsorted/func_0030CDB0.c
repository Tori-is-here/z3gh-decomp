#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Items {
    s16 v[7];
} Items;

typedef struct Loadout {
    s16 count;
    Items items;
} Loadout;

typedef struct Selection {
    s32 count;
    s32 items[7];
} Selection;

typedef struct Character {
    u8 unknown_00[0x50];
    Loadout loadout;
} Character;

typedef struct Profile {
    u8 unknown_000[0xBA1];
    s8 color;
    u8 unknown_BA2[0xE];
    Loadout loadout;
} Profile;

typedef struct Choices {
    u8 unknown_0000[0x10];
    Profile profiles[8];
    s8 levels[2];
    Loadout loadouts[2];
} Choices;

typedef struct Save {
    u8 unknown_00[0x1A];
    s8 slot;
    u8 unknown_1B;
    s8 opponent;
    s8 side;
    s8 stage;
    s8 characters[2];
    s8 colors[2];
    u8 unknown_23[3];
    s8 controller;
} Save;

typedef struct Settings {
    s8 players;
    u8 unknown_0001[0x624F];
    s8 cursors[2];
    s8 rounds;
    s8 controller;
} Settings;

typedef struct Path {
    f32 position[3], target[3];
} Path;

typedef struct Node {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Path path;
} Node;

typedef struct Clip {
    s32 timeline;
    s32 unknown_04;
    s32 frame;
    u8 unknown_0C[0x24];
} Clip;

typedef struct Entry {
    s32 time;
    s8 state;
    u8 unknown_05[3];
    s16 character;
    s16 player;
    f32 x, y;
} Entry;

typedef struct Board {
    u8 unknown_000[0x44];
    Node *node;
    s32 mode;
    u8 unknown_04C[4];
    f32 speed;
    f32 base_speed;
    u8 unknown_058[8];
    s32 controllers;
    u8 unknown_064[0x18];
    Clip clips[13];
    Entry entries[32];
} Board;

typedef struct Icon {
    s32 unknown_00[3];
    f32 target;
    f32 speed;
    s32 unknown_14;
    Entry *entry;
} Icon;

typedef struct Task {
    u8 unknown_00[0x30];

    union {
        s32 step;
        Icon icon;
    } data;
} Task;

extern Board *D_00428554;
extern Settings D_0057E940;
extern Save D_0046A5B0;
extern Choices D_00578830;
extern Character D_00400210[];
extern s16 D_00422B30[];
extern u16 D_0058664C[][0x5C], D_0058664E[][0x5C];
extern u16 D_00586704[], D_00586706[];
extern f32 D_004960D0[];
extern f32 D_0042803C;
extern const char D_00427350[];
extern f32 distance_between_xyz_points(void *, void *);
extern s32 func_00145040(s32, s32, s32, s32);
extern s32 func_00145200(s32, s32, f32);
extern void func_001F3620(s32, s32);
extern void func_00272000(Selection *, s32);
extern void func_00304990(s32);
extern void func_0030B970(void *);
extern void func_0030BFB0(void);
extern void func_0030CC20(void *);
extern void *memset(void *, s32, u32);
extern Task *register_tcb(void *, void *, s32, s32, s32, const char *);

static inline void play_sound(s32 number)
{
    func_00145200(1, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(1, 0, number, 0);
}

static inline void use_controller(s32 number)
{
    if (number >= 0)
        D_00428554->controllers |= 1 << number;
}

static inline s32 has_arrived(void)
{
    Path *path = &D_00428554->node->path;
    f32 position[4] = {0};

    position[0] = path->position[0];
    position[1] = path->position[1];
    position[2] = path->position[2];
    {
        f32 target[4] = {0};

        target[0] = path->target[0];
        target[1] = path->target[1];
        target[2] = path->target[2];
        return distance_between_xyz_points(target, position) <= 0.1f ? 1 : 0;
    }
}

/* The tournament board before a fight: waits for a button, fills in the characters, colours, capsules and
 * controllers of the fight, moves the two icons up and then goes on. */
void func_0030CDB0(Task *task)
{
    s32 *step = &task->data.step;
    s32 players = 0;
    s32 first = -1;
    s32 second = first;
    s32 buttons;
    Board *board = D_00428554;
    f32 speed = board->base_speed;
    s32 held;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 n;

    if (D_0057E940.players == 1) {
        players = 1;
        first = D_0046A5B0.controller;
        buttons = D_0058664E[first][0];
        second = first;
    } else if (D_0057E940.players == 2) {
        s16 *numbers = &board->entries[0].player;

        if (numbers[D_0057E940.cursors[0] * 10] == 0) {
            if (numbers[D_0057E940.cursors[1] * 10] == 1) {
                first = D_0046A5B0.controller;
                second = 1 - first;
                buttons = D_0058664E[0][0] | D_00586706[0];
                players = 3;
            } else {
                players = 2;
                first = D_0046A5B0.controller;
                buttons = D_0058664E[first][0];
            }
        } else if (numbers[D_0057E940.cursors[1] * 10] == 0) {
            if (numbers[D_0057E940.cursors[0] * 10] == 1) {
                second = D_0046A5B0.controller;
                first = 1 - second;
                buttons = D_0058664E[0][0] | D_00586706[0];
                players = 3;
            } else {
                players = 2;
                second = D_0046A5B0.controller;
                buttons = D_0058664E[second][0];
            }
        } else if (numbers[D_0057E940.cursors[0] * 10] == 1) {
            if (numbers[D_0057E940.cursors[1] * 10] == 0) {
                second = D_0046A5B0.controller;
                first = 1 - second;
                buttons = D_0058664E[0][0] | D_00586706[0];
                players = 3;
            } else {
                players = 2;
                first = 1 - D_0046A5B0.controller;
                buttons = D_0058664E[first][0];
            }
        } else if (numbers[D_0057E940.cursors[1] * 10] == 1) {
            if (numbers[D_0057E940.cursors[0] * 10] == 0) {
                first = D_0046A5B0.controller;
                second = 1 - first;
                buttons = D_0058664E[0][0] | D_00586706[0];
                players = 3;
            } else {
                players = 2;
                second = 1 - D_0046A5B0.controller;
                buttons = D_0058664E[second][0];
            }
        }
    } else {
        buttons = D_0058664E[0][0] | D_00586706[0];
        first = 0;
        second = 1;
        for (i = 0; i < 2; i++) {
            if (board->entries[D_0057E940.cursors[i]].player >= 0)
                players |= 1 << i;
        }
    }

    held = D_0058664C[0][0] | D_00586704[0];
    if (held & 0x800)
        speed *= 4.0f;
    if (held & 0x400)
        speed *= 4.0f;
    board->speed = speed;
    switch (*step) {
    case 0:
        if (buttons & 0x4000) {
            D_0057E940.controller = D_0046A5B0.controller;
            use_controller(first);
            use_controller(second);
            for (i = 0; i < 2; i++) {
                s32 player = D_00428554->entries[D_0057E940.cursors[i]].player;

                if (player >= 0) {
                    Selection selection;

                    D_0046A5B0.characters[i] =
                        D_00422B30[D_00428554->entries[D_0057E940.cursors[i]].character];
                    D_0046A5B0.colors[i] = D_00578830.profiles[player].color;
                    D_00578830.levels[i] = 3;
                    D_00578830.loadouts[i].count = D_00578830.profiles[player].loadout.count;
                    D_00578830.loadouts[i].items = D_00578830.profiles[player].loadout.items;
                    selection.count = 7;
                    for (j = 0; j < 7; j++) {
                        if (D_00578830.loadouts[i].items.v[j] > 0)
                            selection.items[j] = D_00578830.loadouts[i].items.v[j];
                        else
                            selection.items[j] = -1;
                    }
                    if (D_0046A5B0.slot != 3)
                        func_00272000(&selection, 0x10);
                    for (j = 0; j < 7; j++) {
                        D_00578830.loadouts[i].items.v[j] = selection.items[j];
                        D_00578830.loadouts[i].count = selection.count;
                    }
                } else {
                    if (D_0046A5B0.slot != 3) {
                        Character *character =
                            &D_00400210[D_00422B30[D_00428554->entries[D_0057E940.cursors[i]].character]];

                        D_00578830.loadouts[i].count = character->loadout.count;
                        for (k = 0; k < 7; k++) {
                            if (character->loadout.items.v[k] > 0)
                                D_00578830.loadouts[i].items.v[k] = character->loadout.items.v[k];
                        }
                    } else {
                        D_00578830.loadouts[i].count = 1;
                        D_00578830.loadouts[i].items.v[0] =
                            D_00428554->entries[D_0057E940.cursors[i]].character + 0xCF;
                    }
                    D_0046A5B0.characters[i] =
                        D_00422B30[D_00428554->entries[D_0057E940.cursors[i]].character];
                    D_0046A5B0.colors[i] = 0;
                    D_00578830.levels[i] = 3;
                }
            }
            if (D_0046A5B0.characters[0] == D_0046A5B0.characters[1] &&
                D_0046A5B0.colors[0] == D_0046A5B0.colors[1]) {
                D_0046A5B0.colors[0] = 0;
                D_0046A5B0.colors[1] = 1;
            }
            if (D_00428554->entries[D_0057E940.cursors[0]].player >= 0) {
                D_0046A5B0.side = 0;
                if (D_0057E940.players > 3)
                    D_0046A5B0.controller = first;
                else if (D_0057E940.players != 1)
                    D_0046A5B0.controller = first;
            } else {
                D_0046A5B0.side = 1;
                D_0046A5B0.controller = second;
            }
            if (D_0046A5B0.slot != 3)
                D_0046A5B0.stage = 0;
            else
                D_0046A5B0.stage = 8;
            switch (players) {
            case 1:
                D_0046A5B0.opponent = 1;
                break;
            case 2:
                D_0046A5B0.opponent = 2;
                break;
            case 3:
                D_0046A5B0.opponent = 0;
                break;
            }
            func_001F3620(0x12, 0);
            D_00428554->mode = 4;
            {
                s32 timelines[4][2] = {{10, 6}, {12, 8}, {11, 7}, {13, 9}};
                Clip *clip = &D_00428554->clips[6];

                for (l = 0; l < 4; l++, clip++)
                    if (clip->timeline != timelines[l][0]) {
                        clip->frame = 0;
                        clip->timeline = timelines[l][0];
                    }
            }
            set_task_callback(D_00428554->node, func_0030BFB0);
            ++*step;
        }
        break;
    case 1:
        if (!has_arrived())
            return;
        for (n = 0; n < 2; n++) {
            Icon *icon = &register_tcb(func_0030B970, NULL, 0x3000, 0x200, 0x2000, D_00427350)->data.icon;

            memset(icon, 0, sizeof(Icon));
            icon->entry = &D_00428554->entries[D_0057E940.cursors[n]];
            icon->target = icon->entry->y - 100.0f;
            icon->speed = -5.0f * D_0042803C;
            icon->entry->state = 2;
        }
        play_sound(3);
        func_00304990(1);
        ++*step;
        break;
    case 2:
        if (D_00428554->entries[D_0057E940.cursors[0]].state == 1 &&
            D_00428554->entries[D_0057E940.cursors[1]].state == 1) {
            set_task_callback(task, func_0030CC20);
            *step = 0;
        }
        break;
    }
}
