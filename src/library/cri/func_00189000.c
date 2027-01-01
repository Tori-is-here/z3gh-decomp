#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    s32 *unknown_AC;
} Object;

typedef struct Object2 {
    u8 pad_00[0x50];
    s32 unknown_50;
    s32 unknown_54;
    s32 unknown_58;
    s32 unknown_5C;
} Object2;

void func_001A4568(s32 *, s32 *, s32 *);

void func_00189000(Object *arg0, s32 arg1, Object2 *arg2)
{
    s32 stack[4];

    func_001A4568(arg0->unknown_AC, stack, &stack[1]);
    arg2->unknown_58 = 0;
    arg2->unknown_50 = stack[0];
    arg2->unknown_54 = stack[1];
    arg2->unknown_5C = 0;
}
