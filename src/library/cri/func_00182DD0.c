#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 unknown_08;
    s32 unknown_0C;
} Object;

void func_00182DD0(Object *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4)
{
    s32 width = arg0->unknown_08;
    s32 height = arg0->unknown_0C;

    *arg3 = (width / 2 + 31) / 32 * 32;
    *arg4 = height / 2;
    *arg1 = width;
    *arg2 = height;
}
