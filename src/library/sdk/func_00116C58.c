#include "common.h"

typedef struct Slot {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 pad_14[0x8];
} Slot;

extern Slot D_00430610[][4];

typedef struct Object {
    u8 pad_00[0x58];
    s32 unknown_58;
} Object;

Object *func_00116BF8(s32, s32);

s32 func_00116C58(s32 arg0, s32 arg1)
{
    if (D_00430610[arg0][arg1].unknown_10 == 0)
        return 0;
    return func_00116BF8(arg0, arg1)->unknown_58;
}
