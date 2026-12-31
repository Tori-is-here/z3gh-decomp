#include "m2c_prelude.h"

typedef struct Character {
    u8 unknown_0000[0xB70];
    s32 action;
    u8 unknown_0B74[0x2C];
    s32 stage;
    u8 unknown_0BA4[0x7AC];
    s32 slot;
    struct Character *owner;
    u8 unknown_1358[0x700];
    s16 selector;
    u8 unknown_1A5A[0x2A2];
    s32 kind;
} Character;

typedef struct State {
    u8 unknown_00[0x14];
    s32 action;
    u8 unknown_18[0x12];
    s16 selector;
    u8 unknown_2C[0xC];
    s32 previous;
    u8 unknown_3C[0x444];
} State;

typedef struct Data {
    u8 unknown_00[0x10];
    State states[1];
} Data;

extern u8 *D_00427A5C;
extern s32 func_0024CF70(s32, Character *);
extern s32 evaluate_character_resource_selector(Character *, s32);
extern s32 func_00257490(s32, Character *, s32);
extern void func_0024A410(s32, Character **);

static inline State *get_state(s32 slot)
{
    return &((Data *)D_00427A5C)->states[slot];
}

void func_0024ACC0(s32 event, Character **parameters)
{
    Character *character;
    State *state;

    if ((event >= 200 && event < 300) || (event >= 400 && event < 500)) {
        character = (*parameters)->owner;
        state = get_state(character->slot);
    } else {
        character = *parameters;
        state = get_state(character->slot);
    }
    if (state->action == -1) {
        state->action = character->action;
        if ((u32)(event - 300) <= 3)
            state->previous = character->action;
        state->selector = evaluate_character_resource_selector(character, character->selector) - 1;
        if (state->selector < 0)
            state->selector = 0;
    }
    if (character->kind == 11 && character->stage == 3) {
        if (event == 36 || event == 37 || event == 44 || event == 4 || event == 5 || event == 12)
            event += 10;
        else if (event == 0 || event == 1)
            event += 2;
    }
    if (event < 4 || event >= 350)
        func_00257490(event, character, 0);
    else if (event < 4 || event >= 300)
        func_0024A410(event, parameters);
    else
        func_0024CF70(event, character);
}
