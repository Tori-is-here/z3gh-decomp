#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C70];
    s32 unknown_1C70;
} Object;

typedef struct Object2 {
    u8 pad_00[0x1C];
    s32 unknown_1C;
    s32 unknown_20;
} Object2;

void func_00199E60(void *);

void func_0019A528(Object *arg0, s32 arg1)
{
    s32 temp_s0;
    Object2 *temp_s0_2;

    temp_s0 = arg0->unknown_1C70;
    temp_s0_2 = temp_s0 + 0xFC8;
    func_00199E60(temp_s0 + 0x1038);
    temp_s0_2->unknown_1C = 1;
    temp_s0_2->unknown_20 = arg1;
}
