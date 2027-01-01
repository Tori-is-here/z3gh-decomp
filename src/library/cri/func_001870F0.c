#include "common.h"

typedef struct Object {
    u8 pad_00[0x80];
    s32 unknown_80;
} Object;

void *sceDmaGetChan(u32);
void func_00101E90(s32 *, u32, s32);

s32 func_001870F0(s32 arg0, s32 arg1, u32 arg2)
{
    Object *temp_v0;
    s32 var_s0;
    s32 var_s1;
    u32 var_s2;

    var_s0 = arg1;
    var_s1 = arg0;
    var_s2 = arg2;
    temp_v0 = sceDmaGetChan(8U);
    temp_v0->unknown_80 = var_s1;
    var_s0 = (var_s0 < 0) ? (var_s0 + 0xF) : var_s0;
    func_00101E90(temp_v0, var_s2, var_s0 >> 4);
    return 0;
}
