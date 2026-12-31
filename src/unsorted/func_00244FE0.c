#include "m2c_prelude.h"

typedef struct Character {
    u8 unknown_0000[0xB9C];
    s32 motion;
    u8 unknown_0BA0[0x115C];
    s32 action;
    u8 unknown_1D00[0x330];
} Character;

typedef struct Scene {
    u8 unknown_0000[0x830];
    Character characters[4];
} Scene;

typedef struct Data {
    u8 unknown_00[0x14];
    s32 current;
    u8 unknown_18[0x20];
    s32 last;
} Data;

typedef struct Side {
    u8 unknown_00[0x10];
    Data data;
    u8 unknown_4C[0x434];
} Side;

extern Scene *g_render_data_base;
extern Side *D_00427A5C;

static inline s32 is_changed(s32 side)
{
    Character *character = &g_render_data_base->characters[side];
    s32 result = 0;

    if (character->action == 0x28 || character->action == 0x29 || character->action == 0x15 ||
        character->action == 0x12 || character->action == 5 || character->action == 0x14 ||
        character->action == 0x23 || character->motion == 0x46 || character->motion == 0x47 ||
        character->motion == 0x5C) {
        Data *data = &D_00427A5C[side].data;

        if (data->current != -1 && data->current != data->last)
            result = 1;
    }
    return result != 0;
}

s32 func_00244FE0(s32 side)
{
    return !is_changed(side);
}
