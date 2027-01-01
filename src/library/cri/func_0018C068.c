#include "common.h"

typedef struct Object {
    u8 pad_00[0x50];
    s32 unknown_50;
    s32 unknown_54;
} Object;

s32 *func_00185CF8(void);

void func_0018C068(s32 arg0, s32 arg1)
{
    Object *temp_v0;

    temp_v0 = func_00185CF8();
    temp_v0->unknown_50 = arg0;
    temp_v0->unknown_54 = arg1;
}
