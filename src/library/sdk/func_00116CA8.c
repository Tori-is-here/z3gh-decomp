#include "common.h"

typedef struct Slot {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 pad_14[8];
} Slot;

extern Slot D_00430610[][4];

s32 disable_interrupts(void);
s32 enable_interrupts(void);

typedef struct Object {
    u8 pad_00[0x60];
    s32 unknown_60;
} Object;

Object *func_00116BF8(s32, s32);
void *memcpy(void *, const void *, u32);

s32 func_00116CA8(s32 arg0, s32 arg1, void *arg2)
{
    s32 enabled;
    Object *state;

    if (D_00430610[arg0][arg1].unknown_10 == 0)
        return 0;
    enabled = disable_interrupts();
    state = func_00116BF8(arg0, arg1);
    memcpy(arg2, state, state->unknown_60);
    if (enabled == 1)
        enable_interrupts();
    return state->unknown_60;
}
