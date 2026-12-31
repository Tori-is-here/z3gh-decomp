#include "m2c_prelude.h"

typedef struct Action {
    u8 unknown_00[9];
    s8 cost;
    u8 unknown_0A[10];
} Action;

typedef struct Actions {
    u8 unknown_00[0xD4];
    Action entries[1];
} Actions;

typedef struct Character {
    u8 unknown_0000[0x650];
    u8 animation[0x554];
    s32 level;
    u8 unknown_0BA8[8];
    s16 *selectors;
    u8 unknown_0BB4[0x79C];
    s32 side;
    u8 unknown_1354[0x6EC];
    f32 duration;
    f32 speed;
    s32 forced_level;
    u8 unknown_1A4C[0x2AC];
    Actions *actions;
    u8 unknown_1CFC[0xBC];
    s32 resources[1];
    u8 unknown_1DBC[0x253];
    s8 mode;
} Character;

typedef struct Request {
    u8 unknown_00[0x20];
    s32 side;
    u8 unknown_24[4];
    s16 level;
    u8 unknown_2A[0x16];
} Request;

typedef struct Event {
    s32 side;
    s32 variant;
    s32 cost;
} Event;

extern void select_character_animation_variant(void *, s32);
extern s32 count_character_animation_selector_matches(s32, s32);
extern void func_0022AA80(s32, void *);
extern void func_002481B0(s32, Request *);

static inline f32 get_cost(Character *character)
{
    if (character->selectors[0] != 0 && count_character_animation_selector_matches(0, 0x1B) > 0)
        return 0.0f;
    return character->actions->entries[character->level].cost * 1000;
}

void func_001E2500(Character *character, s32 level, s32 variant)
{
    Request request;
    Event event;

    character->duration = 1800.0f;
    character->forced_level = level;
    character->speed = 1.0f;
    character->mode = 0;
    if (character->resources[variant] != 0) {
        select_character_animation_variant(character->animation, variant);
        event.side = character->side;
        event.variant = variant;
        event.cost = get_cost(character);
        func_0022AA80(8, &event);
        request.side = character->side;
        request.level = character->level;
        func_002481B0(1, &request);
    }
}
