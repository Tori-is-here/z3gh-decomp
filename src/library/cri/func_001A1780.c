#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 *unknown_08;
    u8 pad_0C[0x4];
    s32 unknown_10;
} Object;

void func_001A17B0(u8 *, s32 *, s32);

s32 func_001A1780(u8 *arg0)
{
    s32 *temp_a1;
    Object *temp_v0;

    temp_v0 = arg0 + 0x1E00;
    temp_a1 = arg0 + 0x31B0;
    temp_v0->unknown_08 = temp_a1;
    func_001A17B0(arg0, temp_a1, temp_v0->unknown_10);
    return 0;
}
