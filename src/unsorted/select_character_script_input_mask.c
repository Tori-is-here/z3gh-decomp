#include "m2c_prelude.h"
typedef struct Animation { u8 unknown_000[0x124]; u8 tries; } Animation;
typedef struct State { u8 unknown_00[8]; Animation *animation; u8 unknown_0C[0x30]; s16 counter; u8 unknown_3E[0x82]; } State;
typedef struct Request { s32 is_fixed; s32 counter; s32 previous; s32 allowed; } Request;
typedef struct Character { u8 unknown_0000[0x1350]; s32 number; } Character;
extern State D_00541920[];
extern u8 D_00427A48, D_00427A49, D_00427A4A, D_00427A4B;
extern u32 advance_pseudorandom_state(s32);
static inline u32 get_random(void)
{
    return advance_pseudorandom_state(0x20) / 10;
}
static inline s8 pick_input(const s8 *inputs, Request *request)
{
    s32 i = get_random() & 3;
    const s8 *entry = &inputs[i];
    s32 input = *entry;

    while (!(input & request->allowed)) {
        i = (i + 1) & 3;
        entry = &inputs[i];
        input = *entry;
    }
    return input;
}
static inline s8 pick_next_input(const s8 *inputs, Request *request)
{
    s32 input;
    s32 i = get_random() & 3;
    const s8 *entry = &inputs[i];

    input = *entry;

    while (!(input & request->allowed)) {
        i = (i + 1) & 3;
        entry = &inputs[i];
        input = *entry;
    }
    return input;
}
s32 select_character_script_input_mask(Character *character, Request *request)
{
    s8 inputs[4];
    State *state = &D_00541920[character->number];
    Animation *animation = state->animation;
    s32 input;
    s32 tries;

    inputs[0] = D_00427A48;
    inputs[1] = D_00427A49;
    inputs[2] = D_00427A4A;
    inputs[3] = D_00427A4B;
    if (request->allowed == 0)
        return 0;
    if (state->counter < request->counter) {
        state->counter = request->counter;
        return 0;
    }
    if (state->counter - request->counter < 5)
        return 0;
    state->counter = request->counter;
    if (request->counter >= 0x3C) {
        if (get_random() % 100 < 98)
            return 0;
    }
    input = pick_input(inputs, request);
    if (request->previous != 0 && request->is_fixed == 0) {
        tries = animation->tries;
        while (request->previous != input && tries != 0) {
            input = pick_next_input(inputs, request);
            tries--;
        }
    }
    return input;
}
