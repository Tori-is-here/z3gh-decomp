#include "m2c_prelude.h"

typedef struct Player {
    s8 character;
    s8 costume;
    s8 capsules[8];
} Player;

typedef struct Settings {
    s16 unknown_00;
    s16 unknown_02;
    s16 unknown_04;
    Player players[2];
    u8 unknown_1A[4];
    s16 unknown_1E;
    s16 unknown_20;
    s16 unknown_22;
    s32 unknown_24;
    s32 unknown_28;
    s16 unknown_2C;
    s16 unknown_2E;
    s32 unknown_30;
    f32 unknown_34;
    f32 unknown_38;
    u8 unknown_3C[5];
    s8 unknown_41;
} Settings;

typedef struct Scene {
    u8 unknown_000[0x44A];
    s16 unknown_44A;
    s16 unknown_44C;
    s16 unknown_44E;
    s32 characters[2];
    s32 capsules[2][8];
    s32 costumes[2];
    s16 unknown_4A0;
    s16 unknown_4A2;
    s16 unknown_4A4;
    s16 unknown_4A6;
    s16 unknown_4A8;
    s32 unknown_4AC;
    s32 unknown_4B0;
    f32 unknown_4B4;
    f32 unknown_4B8;
} Scene;

extern Scene *g_mode_reset_word_00428500;
extern u8 D_00496098[];
extern s8 D_00428510;

s32 func_002E7310(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    Settings *settings = (Settings *)D_00496098;
    s32 changes = 0;
    s32 i, j;

    if (settings->unknown_00 != scene->unknown_44A)
        changes++;
    if (settings->unknown_02 != scene->unknown_44E)
        changes++;
    if (settings->unknown_04 != scene->unknown_44C)
        changes++;
    for (i = 0; i < 2; i++) {
        Player *player = &settings->players[i];

        if (player->character != scene->characters[i])
            changes++;
        if (player->costume != scene->costumes[i])
            changes++;
        for (j = 0; j < 8; j++) {
            if (player->capsules[j] != scene->capsules[i][j])
                changes++;
        }
    }
    if (settings->unknown_2C != scene->unknown_4A0)
        changes++;
    if (settings->unknown_1E != scene->unknown_4A2)
        changes++;
    if (settings->unknown_20 != scene->unknown_4A4)
        changes++;
    if (settings->unknown_24 != scene->unknown_4A6)
        changes++;
    if (settings->unknown_28 != scene->unknown_4A8)
        changes++;
    if (settings->unknown_30 != scene->unknown_4B0)
        changes++;
    if (settings->unknown_34 != scene->unknown_4B4)
        changes++;
    if (settings->unknown_38 != scene->unknown_4B8)
        changes++;
    if (settings->unknown_41 != D_00428510)
        changes++;
    return changes;
}
