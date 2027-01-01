#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    volatile s32 unknown_44;
    s32 state;
    u8 pad_4C[0x324C];
    s32 unknown_3298;
} Object;

s64 func_001A62F0(void);
void func_0019B088(Object *);
s32 func_0019B0C8(Object *);
s32 func_0019B0F8(Object *);
s32 func_0019B490(Object *);
s32 func_0019B530(Object *);
s32 func_0019B5A0(Object *);
void func_001A0070(s32 *, s64);

void func_0019AF70(Object *arg0)
{
    s32 state = arg0->state;
    s64 start;

    if (state != 1 && state != 2 && state != 3 && state != 4)
        return;
    if (arg0->unknown_44 == 0)
        return;
    arg0->unknown_44 = 0;
    start = func_001A62F0();
    if (state == 2 || state == 3 || state == 4) {
        func_0019B088(arg0);
    }
    state = arg0->state;
    switch (state) {
    case 1:
        state = func_0019B0C8(arg0);
        break;
    case 2:
        state = func_0019B0F8(arg0);
        break;
    case 3:
        state = func_0019B490(arg0);
        break;
    case 4:
        state = func_0019B530(arg0);
        break;
    case 6:
        state = func_0019B5A0(arg0);
        break;
    case 0:
    case 5:
        break;
    }
    arg0->state = state;
    func_001A0070(&arg0->unknown_3298, func_001A62F0() - start);
}
