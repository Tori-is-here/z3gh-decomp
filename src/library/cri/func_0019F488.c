#include "common.h"

typedef struct Object {
    u8 pad_00[0x280];
    s32 unknown_280;
    s32 unknown_284;
} Object;

typedef struct Object2 {
    u8 pad_00[0x44];
    s32 unknown_44;
} Object2;

s32 func_0019EEB8(s32, s32, s32);
void func_0019E9F0(s32, void *);

void func_0019F488(Object2 *arg0)
{
    s32 stack[4];
    Object *temp_s0;

    temp_s0 = (u8 *)arg0 + 0xCC0;
    func_0019EEB8(arg0, stack, &stack[1]);
    if ((temp_s0->unknown_280 != stack[0]) || (temp_s0->unknown_284 != stack[1])) {
        func_0019E9F0(arg0, temp_s0);
        temp_s0->unknown_280 = stack[0];
        temp_s0->unknown_284 = stack[1];
    }
    arg0->unknown_44 = 1;
}
