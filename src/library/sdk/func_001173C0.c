#include "common.h"

typedef struct Actuator {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    u8 unknown_0C[6];
} Actuator;

typedef struct Slot {
    s32 unknown_00;
    Actuator *unknown_04;
    u8 pad_08[0x14];
} Slot;

extern Slot D_00430610[][4];

typedef struct Object {
    u8 pad_00[0x72];
    u8 unknown_72;
} Object;

Object *func_00116BF8(s32, s32);
s32 func_00116840(s32, s32);

s32 func_001173C0(s32 arg0, s32 arg1, const u8 *arg2)
{
    s32 i;
    Actuator *actuator;
    s32 result;

    if (func_00116BF8(arg0, arg1)->unknown_72 != 1)
        return 0;
    actuator = D_00430610[arg0][arg1].unknown_04;
    for (i = 0; i < 6; i++)
        actuator->unknown_0C[i] = arg2[i];
    result = 1;
    actuator->unknown_04 = result;
    actuator->unknown_08 = 6;
    if (func_00116840(arg0, arg1) != 1)
        result = 0;
    return result;
}
