#include "m2c_prelude.h"

typedef struct Buttons {
    s8 values[8];
} Buttons;

/* The options as the game keeps them. */
typedef struct Options {
    s16 unknown_00, unknown_02, unknown_04;
    s8 unknown_06, unknown_07;
    Buttons first_buttons;
    s8 unknown_10, unknown_11;
    Buttons second_buttons;
    u8 unknown_1A[4];
    s16 unknown_1E, unknown_20;
    s32 unknown_24, unknown_28;
    s16 unknown_2C;
    s32 unknown_30;
    f32 levels[3];
    s8 unknown_40, unknown_41, unknown_42;
} Options;

/* The same options in a save. */
typedef struct SavedOptions {
    s16 unknown_00, unknown_02, unknown_04, unknown_2C;
    s8 unknown_06, unknown_07;
    Buttons first_buttons;
    s8 unknown_10, unknown_11;
    Buttons second_buttons;
    s16 unknown_1E, unknown_20, unknown_24, unknown_28;
    u8 unused_24;
    s8 unknown_30;
    s8 levels[3];
    s8 unknown_40, unknown_41, unknown_42;
} SavedOptions;

typedef struct Slot {
    u8 unknown_0000[0x11E7];
    s8 character;
    u8 capsules[8];
    u8 unknown_11F0[16];
    s32 unknown_1200;
    u8 unknown_1204[12];
} Slot;

typedef struct Game {
    u8 unknown_00[0x80];
    u128 unknown_80, unknown_90;
    s32 unknown_A0;
    s8 unknown_A4, unknown_A5, unknown_A6, unknown_A7;
    u8 unknown_A8[3];
    s8 unknown_AB;
    s32 unknown_AC, unknown_B0;
    s64 unknown_B8;
    s8 unknown_C0, unknown_C1, unknown_C2;
    u8 unknown_C3[13];
    u8 unknown_D0[0x80];
    Slot slots[38];
    s64 unknown_2AFB0;
    s32 unknown_2AFB8, unknown_2AFBC;
    s8 unknown_2AFC0;
    u8 unknown_2AFC1[0x28];
    u8 unknown_2AFE9[0x267];

    union {
        s16 version;
        u8 data[0x216];
    } unknown_2B250;

    u8 unknown_2B466[0x682];
    Options options;
} Game;

typedef struct SavedSlot {
    s8 character;
    u8 capsules[7];
    s32 unknown_1200;
} SavedSlot;

typedef struct Save {
    u8 signature[8];
    u8 unknown_08[0x28];
    u128 unknown_30, unknown_40;
    s32 unknown_50, random[3];
    SavedOptions options;
    s8 unknown_8C;
    s64 unknown_90;
    s32 unknown_98, unknown_9C;
    s8 unknown_A0, unknown_A1, unknown_A2, unknown_A3;
    s16 unknown_A4;
    s8 unknown_A6, unknown_A7, unknown_A8, unknown_A9;
    u8 unknown_AA[0x66E];
    SavedSlot slots[38];
    u8 unknown_8E0[0x216];
    s16 version;
    u8 unknown_AF8[38][14];
    u8 unknown_D0C[12];
    u8 unknown_D18[0x88];
    Slot full_slots[11];
    s64 unknown_D450;
    s32 unknown_D458;
    s8 unknown_D45C;
    u8 unknown_D45D[0x260];
} Save;

extern u8 D_00420D00[];
extern s32 advance_pseudorandom_state(s32);

static inline void save_options(SavedOptions *saved, const Options *options)
{
    saved->unknown_00 = options->unknown_00;
    saved->unknown_02 = options->unknown_02;
    saved->unknown_04 = options->unknown_04;
    saved->unknown_2C = options->unknown_2C;
    saved->unknown_06 = options->unknown_06;
    saved->unknown_07 = options->unknown_07;
    saved->first_buttons = options->first_buttons;
    saved->unknown_10 = options->unknown_10;
    saved->unknown_11 = options->unknown_11;
    saved->second_buttons = options->second_buttons;
    saved->unknown_1E = options->unknown_1E;
    saved->unknown_20 = options->unknown_20;
    saved->unknown_24 = options->unknown_24;
    saved->unknown_28 = options->unknown_28;
    saved->unknown_30 = options->unknown_30;
    saved->levels[0] = (u8)(255.0f * options->levels[0]);
    saved->levels[1] = (u8)(255.0f * options->levels[1]);
    saved->levels[2] = (u8)(255.0f * options->levels[2]);
    saved->unknown_40 = options->unknown_40;
    saved->unknown_41 = options->unknown_41;
    saved->unknown_42 = options->unknown_42;
}

void func_001F2B90(Save *save, Game *game)
{
    s32 i;
    Options *options = &game->options;

    memcpy(save, D_00420D00, sizeof(save->signature));
    save->unknown_30 = game->unknown_80;
    save->unknown_40 = game->unknown_90;
    save->unknown_50 = game->unknown_A0;
    save->random[0] = advance_pseudorandom_state(0x20);
    save->random[1] = advance_pseudorandom_state(0x20);
    save->random[2] = advance_pseudorandom_state(0x20);
    save_options(&save->options, options);
    save->unknown_8C = game->unknown_AB;
    save->unknown_A0 = game->unknown_A4;
    save->unknown_A4 = game->unknown_AC;
    save->unknown_98 = game->unknown_2AFB8;
    save->unknown_9C = game->unknown_B0;
    save->unknown_A1 = game->unknown_A5;
    save->unknown_A2 = game->unknown_A6;
    save->unknown_A3 = game->unknown_A7;
    save->unknown_90 = game->unknown_B8;
    save->unknown_A6 = game->unknown_C0;
    save->unknown_A7 = game->unknown_C1;
    save->unknown_A8 = game->unknown_C2;
    save->unknown_A9 = 0;
    memcpy(save->unknown_AA, game->unknown_2B466, 0x66C);
    memcpy(save->unknown_8E0, game->unknown_2B250.data, sizeof(save->unknown_8E0));
    save->version = game->unknown_2B250.version;
    for (i = 0; i < 38; i++)
        memcpy(save->unknown_AF8[i], game->slots[i].unknown_11F0, 14);
    for (i = 0; i < 38; i++) {
        save->slots[i].character = game->slots[i].character;
        memcpy(save->slots[i].capsules, game->slots[i].capsules, 7);
        save->slots[i].unknown_1200 = game->slots[i].unknown_1200;
    }
    memcpy(save->unknown_D18, game->unknown_D0, sizeof(game->unknown_D0));
    memcpy(&save->full_slots[0], &game->slots[0], sizeof(Slot));
    memcpy(&save->full_slots[1], &game->slots[2], sizeof(Slot));
    memcpy(&save->full_slots[2], &game->slots[3], sizeof(Slot));
    memcpy(&save->full_slots[3], &game->slots[4], sizeof(Slot));
    memcpy(&save->full_slots[4], &game->slots[7], sizeof(Slot));
    memcpy(&save->full_slots[5], &game->slots[10], sizeof(Slot));
    memcpy(&save->full_slots[6], &game->slots[11], sizeof(Slot));
    memcpy(&save->full_slots[7], &game->slots[12], sizeof(Slot));
    memcpy(&save->full_slots[8], &game->slots[13], sizeof(Slot));
    memcpy(&save->full_slots[9], &game->slots[17], sizeof(Slot));
    memcpy(&save->full_slots[10], &game->slots[34], sizeof(Slot));
    save->unknown_D450 = game->unknown_2AFB0;
    save->unknown_D458 = game->unknown_2AFBC;
    save->unknown_D45C = game->unknown_2AFC0;
    memcpy(save->unknown_D45D, game->unknown_2AFE9, sizeof(save->unknown_D45D));
}
