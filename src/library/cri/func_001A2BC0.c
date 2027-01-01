#include "common.h"

typedef struct Object {
    u8 pad_00[0x1A];
    u16 unknown_1A;
} Object;

s32 func_001A2948(void *, s32);
s32 func_001A31C8(s32);

s32 func_001A2BC0(void *arg0, s32 arg1, s32 *arg2)
{
    s32 temp_s0;
    Object *temp_s1;
    u16 temp_v1;

    temp_s0 = arg1 & 0xFF;
    temp_s1 = (func_001A2948(arg0, temp_s0));
    if (temp_s1 != 0) {
        if (func_001A31C8(temp_s0) != 0xE0) {
            return 0;
        }
        temp_v1 = temp_s1->unknown_1A;
        *arg2 = ((temp_v1 == 0xFFFF) ? 0 : temp_v1);
        return 1;
    }
    return 0;
}
