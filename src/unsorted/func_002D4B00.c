#include "m2c_prelude.h"

typedef struct {
    s32 unk0;
    s32 index;
    s32 unk8;
    s32 current;
    s32 previous;
    s32 next;
    u8 rest[0x28];
} State;

s32 func_002F5C40(u8 *);
void *memset_00125858(void *, s32, u32);
extern s32 D_0040F7B0[];
extern s32 D_0040F7B4[];
extern u8 *D_00428160;
extern State * D_004284E8;
extern u8 D_00576700[];

s32 func_002D4B00(u8 *arg0)
{
    State *state;
    s32 result = 0;
    if (*((s16 *)(arg0 + 0x152)) == 4) {
        state = (State *)D_00576700;
        D_004284E8 = state;
        memset_00125858(D_004284E8, 0, 0x40);
        state->index = *((s8 *)(D_00428160 + 0x8AF6));
        state->previous = D_0040F7B0[state->index];
        state->current = state->previous;
        if (state->current == 1) {
            state->next = state->current;
        } else {
            state->next = D_0040F7B4[state->index];
        }
        result = func_002F5C40(arg0);
    } else {
        D_004284E8 = 0;
    }
    return result;
}
