#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Loadout {
    s16 count;
    s16 capsules[7];
} Loadout;

typedef struct Player {
    Vector4 position;
    s16 character;
    s16 color;
    s16 unknown_14[2];
    s16 unknown_18;
    s16 controller;
    s16 unknown_1C[2];
    s32 unknown_20;
    s32 health;
    s32 full_health;
    s16 unknown_2C[2];
    s32 unknown_30;
    Loadout loadout;
    u8 unknown_44[12];
} Player;

typedef struct Position {
    f32 x, y, z, w;
} Position;

typedef struct Setup {
    Position origin;
    Player players[4];
    s16 unknown_150;
    s16 kind;
    s16 stage;
    s16 unknown_156;
    s16 unknown_158;
    s16 unknown_15A;
    s32 time;
    s32 unknown_160;
    s32 unknown_164;
    s16 unknown_168;
    s16 unknown_16A;
    s16 unknown_16C;
    s16 unknown_16E;
    s16 unknown_170;
} Setup;

typedef struct Save {
    u8 unknown_00;
    s8 mode;
    u8 unknown_02[0x1A];
    s8 opponent;
    s8 side;
    s8 stage;
    s8 characters[2];
    s8 colors[2];
    u8 unknown_23[3];
    s8 controller;
} Save;

typedef struct Choices {
    u8 unknown_0000[0x5E10];
    s8 levels[2];
    Loadout loadouts[2];
} Choices;

typedef struct Character {
    u8 unknown_00[0x50];
    s16 count;
    s16 capsules[7];
} Character;

extern Setup D_003E9140;
extern Setup D_003E7E30[];
extern Character D_00400210[];
extern Save D_0046A5B0;
extern Choices D_00578830;
extern s16 D_0049609C[];
extern void *memcpy(void *, const void *, u32);
extern void func_001B30D0(Setup *, s32);

/* Fills in the players, their controllers and the stage of a fight for the game mode that was chosen. */
void func_001B33D0(s32 index)
{
    Setup setup = D_003E9140;
    s32 controller;
    s32 side;
    Character *character;
    s32 count;

    switch (D_0046A5B0.mode) {
    case 0: {
        s32 i;

        for (i = 0; i < 2; i++) {
            setup.players[i].character = D_0046A5B0.characters[i];
            setup.players[i].color = D_0046A5B0.colors[i];
            character = &D_00400210[setup.players[i].character];
            count = character->count;
            setup.players[i].loadout.count = count;
            memcpy(setup.players[i].loadout.capsules, character->capsules, count * 2);
            setup.players[i].controller = -1;
        }
        setup.unknown_156 = -1;
        setup.stage = D_0046A5B0.stage;
        setup.kind = 6;
        setup.time = -2;
        break;
    }
    case 3: {
        s32 i;

        for (i = 0; i < 2; i++) {
            setup.players[i].character = D_0046A5B0.characters[i];
            setup.players[i].color = D_0046A5B0.colors[i];
            setup.players[i].full_health = setup.players[i].health = D_00578830.levels[i] * 1000;
            setup.players[i].loadout.count = D_00578830.loadouts[i].count;
            memcpy(setup.players[i].loadout.capsules, D_00578830.loadouts[i].capsules, 14);
        }
        side = D_0046A5B0.side;
        controller = D_0046A5B0.controller;
        switch (D_0046A5B0.opponent) {
        case 0:
            setup.players[0].controller = controller;
            setup.players[1].controller = 1 - controller;
            break;
        case 1:
        case 2:
            setup.players[side].controller = controller;
            setup.players[1 - side].controller = -1;
            break;
        }
        setup.kind = 2;
        setup.stage = D_0046A5B0.stage;
        setup.time = D_0049609C[0];
        break;
    }
    case 4: {
        s32 i;

        for (i = 0; i < 2; i++) {
            setup.players[i].character = D_0046A5B0.characters[i];
            setup.players[i].color = D_0046A5B0.colors[i];
            setup.players[i].loadout.count = D_00578830.loadouts[i].count;
            memcpy(setup.players[i].loadout.capsules, D_00578830.loadouts[i].capsules, 14);
        }
        controller = D_0046A5B0.controller;
        if (controller < 2) {
            setup.players[controller].controller = controller;
            setup.players[1 - controller].controller = -1;
        } else {
            setup.players[0].controller = controller;
            setup.players[1].controller = -1;
        }
        setup.stage = D_0046A5B0.stage;
        setup.kind = 3;
        setup.time = -2;
        break;
    }
    case 2:
    case 6: {
        s32 i;

        for (i = 0; i < 2; i++) {
            setup.players[i].character = D_0046A5B0.characters[i];
            setup.players[i].color = D_0046A5B0.colors[i];
            setup.players[i].full_health = setup.players[i].health = D_00578830.levels[i] * 1000;
            setup.players[i].loadout.count = D_00578830.loadouts[i].count;
            memcpy(setup.players[i].loadout.capsules, D_00578830.loadouts[i].capsules, 14);
        }
        switch (D_0046A5B0.opponent) {
        case 0:
            setup.players[0].controller = 0;
            setup.players[1].controller = 1;
            break;
        case 1:
            setup.players[0].controller = 0;
            setup.players[1].controller = -1;
            break;
        case 2:
            setup.players[0].controller = -1;
            setup.players[1].controller = 1;
            break;
        case 3:
            setup.players[0].controller = -1;
            setup.players[1].controller = -1;
            break;
        }
        setup.kind = 1;
        setup.stage = D_0046A5B0.stage;
        setup.time = D_0049609C[0];
        break;
    }
    case 5:
        memcpy(&setup, &D_003E7E30[index], sizeof(Setup));
        setup.players[0].controller = D_0046A5B0.controller;
        break;
    }
    func_001B30D0(&setup, index);
}
