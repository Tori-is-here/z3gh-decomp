#include "common.h"

typedef struct Object {
    u8 pad_00[0x20];
    u8 unknown_20;
} Object;

s32 func_001A31C8(s32);

s32 func_001A3148(s32 arg0, Object *arg1)
{
    u8 temp_v1;

    if (func_001A31C8(arg0) != 0xC0) {
        return 0;
    }
    temp_v1 = arg1->unknown_20;
    return (temp_v1 >= 2) ? 0 : (temp_v1 != 0);
}
