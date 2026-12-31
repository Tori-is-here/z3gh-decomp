#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Control {
    u8 unknown_00[8];
    u8 *settings;
    s16 *ranges;
    u8 unknown_10[0xB0];
} Control;

extern Control D_00541920[];
extern s8 D_00408900[];
extern u8 *g_render_data_base;
extern u32 advance_pseudorandom_state(s32);
extern f32 measure_maximum_context_planar_distance(s32, s32);

typedef struct State {
    u32 flags;
    u8 unknown_04[6];
    s16 length;
} State;

typedef struct Motion {
    u8 unknown_00[0x20];
    State state;
} Motion;

static inline s32 find_range(s32 distance, s16 *ranges)
{
    if (distance < ranges[0])
        return 0;
    else {
        if ((f32)distance < (ranges[1] * 1.2f))
            return 1;
        else {
            return 2;
        }
    }
}

typedef struct Character {
    u8 unknown_0000[0x650];
    f32 position[4];
    u8 unknown_0660[0xCAC - 0x660];
    s16 action;
    u8 unknown_0CAE[0x1350 - 0xCAE];
    s32 index;
    struct Character *opponent;
    u8 unknown_1358[0x17A0 - 0x1358];
    Motion *motion;
} Character;

static inline f32 side_of(Character *character, Character *opponent)
{
    f32 offset[4];
    vu_subtract(offset, opponent->position, character->position);
    return -(offset[2] * character->position[2] - offset[0] * character->position[2]);
}

static inline u32 random_tenth(void)
{
    return advance_pseudorandom_state(32) / 10;
}

/* Decides from the distance and by chance if a computer fighter sidesteps, and to which side. */
s32 func_00239B90(Character *character)
{
    u8 *rates;
    u32 chance;
    s32 result;
    Character *opponent = character->opponent;
    s32 index = character->index;
    Control *control = &D_00541920[index];
    u8 *settings = control->settings;
    s16 *ranges = control->ranges;
    f32 distance = measure_maximum_context_planar_distance(0, index);
    s32 range = find_range(distance, ranges);
    s32 weight = *(u16 *)(((D_00408900[character->action] * 18) + ((u32)settings)) + 0x2c);
    s16 kind = opponent->action;
    rates = settings + ((s32)(9 * range));
    if (kind == 15 && opponent->motion != NULL) {
        State *state = &opponent->motion->state;
        if ((state->flags & 0x10) && !(state->flags & 4) && distance <= (f32)state->length)
            weight = ((u32)weight) >> 2;
    }
    if ((kind == 9) || (kind == 5))
        weight = ((u32)weight) >> 1;
    chance = ((u32)rates[8] * (u32)weight) >> 8;
    if (random_tenth() % 100 < chance) {
        result = 0x23;
        if ((*((s16 *)(g_render_data_base + 0x7E2)) == 2) || (random_tenth() & 1)) {
            if (side_of(character, opponent) >= 0.0f)
                result = 0x24;
            else
                result = 0x25;
        }
    } else {
        result = -2;
    }
    return result;
}
