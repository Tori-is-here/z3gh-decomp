#include "common.h"

typedef struct Slot {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 pad_14[8];
} Slot;

typedef struct State {
    u8 pad_00[0x71];
    u8 unknown_71;
} State;

extern Slot D_00430610[][4];

s32 disable_interrupts(void);
s32 enable_interrupts(void);
State *func_00116BF8(s32, s32);

s32 scePadSetReqState(s32 arg0, s32 arg1, s32 arg2)
{
    s32 enabled;

    if (D_00430610[arg0][arg1].unknown_10 == 0)
        return 0;
    enabled = disable_interrupts();
    func_00116BF8(arg0, arg1)->unknown_71 = arg2;
    if (enabled == 1)
        enable_interrupts();
    return 1;
}
