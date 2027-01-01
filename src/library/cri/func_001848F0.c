#include "common.h"

typedef struct Object {
    u8 pad_00[0x28];
    s32 unknown_28;
    s32 unknown_2C;
    s32 unknown_30;
} Object;

s32 *func_00185CF8(void);

void func_001848F0(s32 arg0, s32 arg1, s32 arg2)
{
    Object *temp_v0;

    temp_v0 = func_00185CF8();
    temp_v0->unknown_28 = arg0;
    temp_v0->unknown_2C = arg1;
    temp_v0->unknown_30 = arg2;
}
