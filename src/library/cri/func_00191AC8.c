#include "common.h"

typedef struct Object {
    u8 pad_00[0x78];
    s32 unknown_78;
} Object;

typedef struct Object2 {
    u8 pad_00[0x4];
    s32 unknown_04;
    s32 unknown_08;
} Object2;

s32 func_00191AC8(Object *arg0)
{
    Object2 *temp_a0;

    temp_a0 = (u8 *)arg0 + 0x78;
    if (!(arg0->unknown_78 != 0)) {
        return 0;
    }
    return (temp_a0->unknown_04 * 0x64) + temp_a0->unknown_08;
}
