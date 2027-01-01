#include "common.h"

typedef struct Object {
    u8 pad_00[0x88];
    s32 unknown_88;
    s32 unknown_8C;
} Object;

void func_00151B08(Object *arg0, s32 arg1, s32 arg2)
{
    arg0->unknown_8C = (s32)(arg0->unknown_8C + arg2);
    arg0->unknown_88 = (s32)(arg0->unknown_88 + arg2);
}
