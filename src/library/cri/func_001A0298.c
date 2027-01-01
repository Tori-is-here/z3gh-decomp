#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    u8 pad_08[0x4];
    s32 unknown_0C;
    s32 unknown_10;
    u8 pad_14[0xC];
    s32 unknown_20;
} Object;

void func_001A0298(Object *arg0, s32 arg1)
{
    s32 *var_v0;
    s32 var_v1;

    arg0->unknown_04 = 0;
    arg0->unknown_00 = 0;
    var_v1 = 2;
    arg0->unknown_0C = arg1;
    arg0->unknown_10 = 8;
    var_v0 = (u8 *)arg0 + 0x1C;
    do {
        var_v1 -= 1;
        *var_v0 = 8;
        var_v0 = (s32 *)((u8 *)var_v0 - 4);
    } while (var_v1 >= 0);
    arg0->unknown_20 = -1;
}
