#include "m2c_prelude.h"

typedef struct Curve {
    u8 unknown_00[0x14];
    f32 magnitude;
    u8 unknown_18[0x32];
    s16 flags;
    u8 unknown_4C[4];
} Curve;

typedef struct Header {
    u8 unknown_00[0x14];
    Curve *curves;
} Header;

typedef struct Clip {
    s32 unknown_00;
    Header *header;
} Clip;

typedef struct State {
    s16 curves[4];
    u8 unknown_08[0x10];
    s16 start_curve;
    s16 end_curve;
    u8 unknown_1C[8];
    s16 base_curve;
    u8 unknown_26[0x26];
    Clip *clip;
} State;

typedef struct Actor {
    u8 unknown_0000[0x1DB8];
    State **slots[8];
    f32 slot_values[1];
} Actor;

static inline f32 absolute(f32 value)
{
    return value < 0.0f ? -value : value;
}

static inline void mark_curve(Curve *curves, s32 index)
{
    if (!(curves[index].flags & 1))
        curves[index].flags |= 1;
}

static inline f32 get_magnitude(Curve *curves, s32 index)
{
    return absolute(curves[index].magnitude);
}

/* Works out one value of an animation slot from the sizes of its curves. */
void initialize_character_animation_slot_parameter_state(Actor *actor, s32 slot)
{
    State *state = *actor->slots[slot];
    Curve *curves = state->clip->header->curves;
    mark_curve(curves, state->start_curve);
    mark_curve(curves, state->end_curve);
    actor->slot_values[slot] =
        0.5f * (get_magnitude(curves, state->curves[3]) +
                (get_magnitude(curves, state->curves[2]) +
                 (get_magnitude(curves, state->curves[1]) + get_magnitude(curves, state->base_curve)))) -
        get_magnitude(curves, state->curves[0]);
}
