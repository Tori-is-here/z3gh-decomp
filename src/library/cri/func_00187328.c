#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
} Object;

s32 func_00187650(s32, s32 *);
s32 func_001873F8(void *, s32, s32, s32);
void *memcpy(void *, const void *, u32);

extern s32 D_0041D728;

s32 func_00187328(s32 arg0, void *arg1, s32 arg2, Object *arg3)
{
    s32 stack[12];
    s32 temp_s0;

    func_00187650(arg0, &stack[8]);
    temp_s0 = func_001873F8(arg0, (s32)&D_0041D728, stack[8], stack);
    if (stack[1] != 0) {
        memcpy(arg1, stack[1], ((arg2 < stack[2]) ? arg2 : stack[2]));
        arg3->unknown_00 = stack[0];
        arg3->unknown_04 = stack[2];
        arg3->unknown_08 = stack[3];
        arg3->unknown_0C = stack[4];
        arg3->unknown_10 = stack[5];
    } else {
        arg3->unknown_04 = arg3->unknown_00 = 0;
        arg3->unknown_08 = 0;
        arg3->unknown_0C = 0;
        arg3->unknown_10 = 0;
    }
    return temp_s0;
}
