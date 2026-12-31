#include "m2c_prelude.h"

typedef struct InputState {
    u8 unknown_00[0x3C];
    s16 frame;
    s16 target;
    s16 value;
    u8 unknown_42[0x7E];
} InputState;

typedef struct Script {
    s32 arguments[7];
} Script;

typedef struct Fighter {
    u8 unknown_0000[0x1350];
    s32 side;
    u8 unknown_1354[0x494];
    f32 power;
    f32 full_power;
} Fighter;

extern InputState D_00541920[];
extern u32 advance_pseudorandom_state(s32);

static inline u32 get_random(u32 range)
{
    return (advance_pseudorandom_state(32) / 10) % range;
}

/* Script condition: holds once a counter has reached a target that was chosen by chance. */
s32 evaluate_character_script_input_range(Fighter *character, Script *script)
{
    s32 *arguments = script->arguments;
    f32 health;
    s32 frame = arguments[1];
    s32 distance;
    InputState *state = &D_00541920[character->side];
    if (state->frame < frame) {
        state->frame = frame;
        state->target = -1;
        return 0;
    } else if (state->target < 0) {
        s32 most;
        if ((state->frame - frame) < 30)
            return 0;
        else {
            most = 100;
            state->frame = frame;
            if (script->arguments[4] >= script->arguments[6] && get_random(most) < 50) {
                return 0;
            } else {
                f32 rate = character->power / character->full_power;
                s32 low = 75;
                f32 excess;
                s32 own = script->arguments[4] + most * script->arguments[2];
                s32 other = script->arguments[6] + script->arguments[2] * most;
                s32 extra;
                s32 difference;
                f32 bonus;
                s32 high = most;
                health = rate > 0.5f ? rate : 0.5f;
                excess = health - 0.5f;
                bonus = excess * 50.0f;
                extra = bonus;
                high = (s32)extra + high;
                difference = own - other;
                distance = difference < 0 ? -difference : difference;
                if (own >= other) {
                    if (own > other) {
                        high = 100 - distance;
                        high = 75 < high ? high : 75;
                    }
                } else {
                    distance = high > distance ? distance : high;
                    low = (75 + distance) / 2;
                }
                if (high < low) {
                    s32 swap = low;
                    low = high;
                    high = swap;
                }
                state->target = get_random(high - low + 1) + low;
                state->target = state->target % 101;
                state->value = script->arguments[3];
                return 0;
            }
        }
    } else {
        s32 value = script->arguments[3];
        s32 limit = value;
        if (!(state->value < value))
            limit += 100;
        if (state->target <= limit) {
            state->frame = 0;
            return 1;
        } else {
            state->value = value;
            return 0;
        }
    }
}
