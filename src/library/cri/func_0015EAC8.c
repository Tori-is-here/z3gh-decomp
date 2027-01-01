#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
} Object;

s32 func_0015E158(void *, s32);

void func_0015EAC8(Object *arg0, s32 arg1)
{
    arg0->unknown_0C = arg1;
    func_0015E158(arg0, 0);
}
