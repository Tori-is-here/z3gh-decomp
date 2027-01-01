#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    u8 unknown_14;
    u8 unknown_15;
    u8 unknown_16;
} Object;

s32 func_00176130(s32, s32, s32, s32);

void func_001A3898(Object *arg0, s32 arg1, s32 arg2)
{
    func_00176130(arg2, (s32)arg0->unknown_14, (s32)arg0->unknown_15, (s32)arg0->unknown_16);
}
