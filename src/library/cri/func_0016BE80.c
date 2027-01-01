#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    u8 pad_02[0x2];
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
} Object;

s32 func_0016BDE8(s8 *);

void func_0016BE80(Object *arg0)
{
    s32 temp_v0;
    s32 temp_v1;

    arg0->unknown_04 = 0x800;
    temp_v0 = func_0016BDE8((u8 *)arg0 + 0x1C);
    temp_v1 = arg0->unknown_04;
    arg0->unknown_08 = temp_v0;
    arg0->unknown_0C = (((temp_v0 + temp_v1) - 1) / temp_v1);
    arg0->unknown_10 = 0;
    arg0->unknown_18 = 0;
    arg0->unknown_14 = 0;
    arg0->unknown_01 = 0;
    arg0->unknown_00 = 1;
}
