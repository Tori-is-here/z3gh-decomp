#include "common.h"

typedef struct Slot {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 pad_14[8];
} Slot;

extern Slot D_00430610[][4];

typedef struct Object {
    u8 pad_00[0x70];
    u8 unknown_70;
    u8 unknown_71;
} Object;

Object *func_00116BF8(s32, s32);
s32 disable_interrupts(void);
s32 enable_interrupts(void);

s32 func_00116D60(s32 arg0, s32 arg1)
{
    s32 enabled;
    Object *pad;

    if (D_00430610[arg0][arg1].unknown_10 == 0)
        return 99;
    enabled = disable_interrupts();
    pad = func_00116BF8(arg0, arg1);
    if (pad->unknown_70 == 6 && pad->unknown_71 == 2) {
        if (enabled == 1)
            enable_interrupts();
        return 5;
    }
    if (enabled == 1)
        enable_interrupts();
    return pad->unknown_70;
}
