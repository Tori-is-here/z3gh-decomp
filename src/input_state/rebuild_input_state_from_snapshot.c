#include "m2c_prelude.h"
typedef struct {
    u8 prefix[0xa4]; s8 rank; u8 gap[4]; s8 special; s8 count; u8 other;
    s32 direct; u8 gap_b0[8]; s64 mapped;
} InputState;
extern const s16 D_00422B30[38];
extern u8 D_0046A5B0[];
extern s64 D_0046A5B8[];
extern s32 D_0046A5C0[];
void rebuild_input_state_from_snapshot(InputState *state, u8 *input)
{
    s32 i;
    s32 bit_index;
    InputState *singleton;
    s32 slot;
    state->rank = 0;
    state->mapped = 0;
    state->direct = 0;
    state->count = 0;
    state->special = 0;
    if (input[0x200] && state->rank < 0)
        state->rank = 0;
    if (input[0x201] && state->rank <= 0)
        state->rank = 1;
    if (input[0x202] && state->rank < 2)
        state->rank = 2;
    if (input[0x203] && state->rank < 3)
        state->rank = 3;
    i = 0x1f0;
    do {
        if (!input[i])
            break;
        ++i;
        ++state->count;
    } while (i <= 0x1fb);
    for (bit_index = 0x1c9; bit_index <= 0x1ee; ++bit_index) {
        if (input[bit_index])
            state->mapped |= ((s64)1) << D_00422B30[bit_index - 0x1c9];
    }

    singleton = (InputState *)D_0046A5B0;
    if (state == singleton) {
        s64 mapped = state->mapped;
        *D_0046A5B8 |= mapped;
    }
    if (input[0x204])
        state->special = 1;
    else
        state->special = 0;
    for (slot = 0x205; slot <= 0x210; ++slot) {
        if (input[slot]) {
            state->direct |= 1 << slot - 0x205;
            if (state == singleton) {
                s32 direct = state->direct;
                *D_0046A5C0 |= direct;
            }
        }
    }
}
