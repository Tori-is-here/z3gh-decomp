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
    u8 pad_00[0x64];
    u8 unknown_64;
    u8 pad_65[0x1];
    u8 unknown_66;
    u8 pad_67[0xB];
    u8 unknown_72;
    u8 pad_73[0x6];
    u8 unknown_79;
    u8 unknown_7A;
    u8 unknown_7B;
    u8 unknown_7C;
} Object;

Object *func_00116BF8(s32, s32);

s32 scePadGetButtonMask(s32 arg0, s32 arg1)
{
    Object *state;

    if (D_00430610[arg0][arg1].unknown_10 == 0)
        return 0;
    state = func_00116BF8(arg0, arg1);
    if (state->unknown_72 != 1)
        return 0;
    if (state->unknown_64 < 2)
        return 0;
    if (state->unknown_66 < 2)
        return 0;
    return (((state->unknown_79 + ((s64)state->unknown_7A << 8)) + ((s64)state->unknown_7B << 16)) +
            ((s64)state->unknown_7C << 24));
}
