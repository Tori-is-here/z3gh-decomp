#include "m2c_prelude.h"

typedef struct Choice {
    u8 unknown_00[0x20];
    s16 character;
    u8 unknown_22[0x2E];
} Choice;

typedef struct Load {
    s32 request;
    u8 unknown_04[0x10];
    s32 is_done;
    u8 unknown_18[0x208];
} Load;

typedef struct Loads {
    Load own;
    Load other;
    u8 unknown_440[0x40];
} Loads;

typedef struct Work {
    u8 unknown_000[0x50];
    Loads loads[2];
    u8 unknown_950[0x4C];
    s32 common;
} Work;

typedef struct Player {
    u8 unknown_0000[0x1350];
    s32 side;
    u8 unknown_1354[0x9A8];
    s32 character;
    u8 unknown_1D00[0x330];
} Player;

typedef struct RenderData {
    u8 unknown_000[0x830];
    Player players[2];
} RenderData;

typedef struct Info {
    u8 unknown_00[0x2E];
    s16 is_copy;
} Info;

typedef struct Status {
    u8 unknown_000[0x10];
    Info info;
    u8 unknown_040[0x440];
} Status;

extern Work *D_00427A5C;
extern RenderData *g_render_data_base;
extern s32 D_0040A810[];
extern Status D_00542810[];
extern s32 queue_file_read_by_id(s32, s32, s32);

static inline s32 load(Load *load, s32 character)
{
    if (D_0040A810[character] == -1)
        return 0;
    load->request = queue_file_read_by_id(D_0040A810[character], 0, 1);
    load->is_done = 0;
    return load->request;
}

/* Starts reading the files of both chosen characters. */
s32 func_0024BC40(Choice *choices)
{
    s32 i;
    s32 request;

    D_00427A5C->common = queue_file_read_by_id(0x208, 0, 1);
    for (i = 0; i < 2; i++) {
        Player *player = &g_render_data_base->players[i];
        Info *info = &D_00542810[i].info;
        s32 character = choices[i].character;

        request = load(&D_00427A5C->loads[i].own, character);
        info->is_copy = 0;
        if (player->character == 0x23 && (s16)character != 0x23) {
            load(&D_00427A5C->loads[player->side].other, character);
            info->is_copy = 1;
        }
    }
    return request;
}
