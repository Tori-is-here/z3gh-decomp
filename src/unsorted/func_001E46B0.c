#include "m2c_prelude.h"
#include <stddef.h>
#include "vu_inline.h"
typedef union { u128 aligned; f32 lane[4]; } AnimationPositionVector;
typedef struct {
    u8 pad00[0x650];
    AnimationPositionVector stored[2];
    u8 pad670[0x104];
    f32 default_y;
    u8 pad778[0x10A4];
    f32 override_y;
    s16 override_enabled;
    u8 pad181E[0x7D6];
    s8 active_slot;
    u8 pad1FF9[0x15];
    s8 selector;
} AnimationPositionState;

void func_001E46B0(void *animation_state, f32 destination[4])
{
    AnimationPositionState *state = (AnimationPositionState *) animation_state;
    AnimationPositionVector selected;
    s32 selector = state->selector;
    if (selector == (-1))
    {
        AnimationPositionVector *value = &selected;
        vu_copy((void *) value, (void *) (&state->stored[1]));
        selected.lane[1] = 0.5f * (selected.lane[1] + state->default_y);
        if ((((s8) state->active_slot) != (-1)) && (state->override_enabled != 0))
            selected.lane[1] = 0.5f * (selected.lane[1] + state->override_y);
    }
    else
    {
        AnimationPositionVector *value = &selected;
        vu_copy((void *) value, (void *) ((const u8 *) ((((u32) state) + (((u32) selector) * 0x10u)) + 0x650u)));
    }
    {
        f32 delta = selected.lane[1] - destination[1];
        f32 distance = (delta < 0.0f) ? (-delta) : (delta);
        if (distance <= 6.0f)
            selected.lane[1] = destination[1];
    }
    {
        const AnimationPositionVector *value = &selected;
        vu_copy(destination, (void *) value);
    }
}
