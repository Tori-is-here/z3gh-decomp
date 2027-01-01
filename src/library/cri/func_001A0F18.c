#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 size;
    s32 position;
    s32 values[99];
    s32 unknown_1A4;
    s32 unknown_1A8;
} Object;

s32 func_001A0FD8(Object *);

s32 func_001A0F18(Object *arg0, s32 arg1)
{
    s32 *position = &arg0->position;
    s32 result;
    s32 index = *position;

    arg0->values[index % arg0->size] = arg1;
    *position = index + 1;
    result = func_001A0FD8(arg0);
    arg0->unknown_1A4 = result;
    arg0->unknown_1A8 = result;
    return result;
}
