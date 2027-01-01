#include "common.h"

typedef struct Object {
    u8 pad_00[0x18];
    s32 unknown_18;
    u8 pad_1C[0x20];
    void *unknown_3C;
    s32 unknown_40;
    u8 pad_44[0x44];
    s32 unknown_88;
    s32 unknown_8C;
} Object;

void *func_00151AD8(Object *arg0, s32 *arg1, s32 *arg2, s32 *arg3)
{
    *arg1 = arg0->unknown_8C;
    *arg2 = arg0->unknown_40 - arg0->unknown_8C;
    *arg3 = arg0->unknown_18 - arg0->unknown_88;
    return arg0->unknown_3C;
}
