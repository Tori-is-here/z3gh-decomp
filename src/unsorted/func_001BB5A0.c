#include "m2c_prelude.h"

typedef struct Key {
    s16 is_held;
    s16 direction;
} Key;

typedef struct Query {
    u8 unknown_00[0x44];
    s16 unknown_44;
    u8 unknown_46[2];
    s32 buttons[4];
    s32 first;
    s32 second;
    u8 unknown_60[4];
    Key keys[1];
} Query;

typedef struct Character {
    u8 unknown_0000[0xC9C];
    f32 speed;
    u8 unknown_0CA0[0x6C0];
    Query query;
    u8 unknown_13C8[0x4E0];
    f32 gauge;
} Character;

typedef struct RenderData {
    u8 unknown_0000[0x8930];
    f32 speed;
    u8 unknown_8934[0x50];
    s16 unknown_8984;
    u8 unknown_8986[0x16C];
    s8 unknown_8AF2;
} RenderData;

extern RenderData *g_render_data_base;
extern s32 func_001E9C40(Character *);

static inline s32 absolute(s32 value)
{
    return value < 0 ? -value : value;
}

void func_001BB5A0(Character *character)
{
    RenderData *render = g_render_data_base;

    character->gauge -= 3.0f * (render->speed * character->speed);
    if (render->unknown_8984 == 0 && render->unknown_8AF2 == 0) {
        Query *query = &character->query;

        if (character->query.unknown_44 > -1) {
            if (query->buttons[0] == 1)
                character->gauge -= 3.0f;
            if (query->buttons[1] == 1)
                character->gauge -= 3.0f;
            if (query->buttons[2] == 1)
                character->gauge -= 3.0f;
            if (query->buttons[3] == 1)
                character->gauge -= 3.0f;
            if (query->keys[query->first].is_held != 0 && absolute(query->keys[query->first].direction) == 1)
                character->gauge -= 3.5f;
            if (query->keys[query->second].is_held != 0 &&
                absolute(query->keys[query->second].direction) == 1)
                character->gauge -= 3.5f;
        } else {
            s32 cost = func_001E9C40(character);

            character->gauge -= cost;
        }
    }
    if (character->gauge < 0.0f)
        character->gauge = 0.0f;
}
