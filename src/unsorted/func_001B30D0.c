#include "m2c_prelude.h"

typedef struct Description {
    u8 unknown_00[0x50];
    s16 first;
    s16 rest[7];
} Description;

typedef struct Fighter {
    u8 unknown_00[0x10];
    s16 character;
    u8 unknown_12[0x22];
    s16 first;
    s16 rest[7];
    u8 unknown_44[0xC];
} Fighter;

typedef struct Setup {
    u8 unknown_000[0x10];
    Fighter fighters[4];
    u8 unknown_150[2];
    s16 mode;
    s16 level;
    s16 stage;
    u8 unknown_158[4];
    s32 time;
    u8 unknown_160[0x20];
} Setup;

typedef struct Data {
    u8 unknown_0000[0x690];
    Setup setup;
    u8 unknown_0810[0x80E0];
    u8 names[4][8];
    s16 kinds[4];
    s32 count;
    u8 unknown_891C[0x1DA];
    s8 variant;
    u8 unknown_8AF7[9];
} Data;

typedef struct Profile {
    s8 kind;
    u8 name[9];
} Profile;

typedef struct Save {
    u8 unknown_00000[0x1A];
    s8 level;
    s8 difficulty;
    u8 unknown_0001C[0x2BAB7];
    Profile profiles[4];
} Save;

extern Data *g_render_data_base;
extern Data D_0044AF10[];
extern Save D_0046A5B0[];
extern Description D_00400210[];
extern void *memset(void *, s32, u32);
extern void *memcpy(void *, const void *, u32);
extern s8 func_0021AC00(s32, s32);
extern s8 func_0021AD00(s32, s32);
extern s8 func_0021AB30(s32);
extern void func_001ADAF0(void *);
extern void func_001B1010(s32);
extern u32 advance_pseudorandom_state(s32);
extern void func_001CA620(void *);
extern void set_global_flag_001F35C0(void);

/* Copies the battle setup into the render data and completes it: names and kinds
 * of the profiles, the stage, the time limit, a random character for every empty
 * place, and the first character instead of one that may not be chosen. */
void func_001B30D0(void *setup, s16 variant)
{
    s32 i;
    Data *data;

    if (g_render_data_base == 0)
        g_render_data_base = D_0044AF10;
    data = g_render_data_base;
    memset(data, 0, sizeof(Data));
    memcpy(&data->setup, setup, sizeof(Setup));
    data->variant = variant;

    for (i = 0; i < 4; i++) {
        memcpy(data->names[i], D_0046A5B0[0].profiles[i].name, 8);
        data->kinds[i] = D_0046A5B0[0].profiles[i].kind;
    }

    switch (data->setup.mode) {
    case 2:
        data->setup.stage = func_0021AC00(D_0046A5B0[0].level, D_0046A5B0[0].difficulty);
        break;
    case 1:
    case 3:
    case 5:
        data->setup.stage = func_0021AD00(data->setup.level, 0);
        break;
    case 4:
        data->setup.stage = func_0021AB30(data->variant);
        break;
    }

    if (data->setup.time > 0)
        data->setup.time *= 60;
    if (data->setup.mode == 5)
        func_001ADAF0(&data->setup);
    func_001B1010(0);

    {
        s32 locked[35] = {22, 23, 24, 25, 26, 31, 80, 81, 82,  83,  85,  86,  87, 88, 89, 90, 91, 92,
                          93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 66, 67, 74, 75, -1};
        s32 i;

        for (i = 0; i < data->count; i++) {
            Fighter *fighter = &data->setup.fighters[i];
            s32 j;
            const s32 *entry;

            if (fighter->character < 0)
                fighter->character = advance_pseudorandom_state(0x20) % 106;

            j = 0;
            entry = &locked[0];
            if (locked[0] != -1) {
                do {
                    if (fighter->character == *entry) {
                        fighter->character = 0;
                        fighter->first = D_00400210[0].first;
                        memcpy(fighter->rest, D_00400210[0].rest, sizeof(fighter->rest));
                        break;
                    }
                    j++;
                    entry = &locked[j];
                } while (*entry != -1);
            }
        }
    }

    {
        s32 i;

        for (i = 0; i < data->count; i++)
            func_001CA620(&data->setup.fighters[i]);
    }
    set_global_flag_001F35C0();
}
