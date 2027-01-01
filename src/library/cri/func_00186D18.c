#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
    s32 unknown_44;
} Object;

s32 func_0018C898(s32);
void func_0019C920(s32);

void func_00186D18(Object *arg0)
{
    s32 temp_s0;
    s32 temp_v0;

    temp_v0 = arg0->unknown_44;
    temp_s0 = arg0->unknown_40;
    if ((temp_v0 != 0) && (func_0018C898(temp_v0) == 3)) {
        func_0019C920(temp_s0);
    }
}
