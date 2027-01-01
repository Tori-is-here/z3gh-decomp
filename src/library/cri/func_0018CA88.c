#include "common.h"

#define ALIGN(address) ((u8 *)(((u32)(address) + 31) & ~31))

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    u8 *unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    u8 *unknown_18;
} Object;

extern Object D_00444FD0;

void func_0018CA88(Object *arg0)
{
    D_00444FD0.unknown_00 = arg0->unknown_00;
    D_00444FD0.unknown_08 = ALIGN(arg0->unknown_08);
    D_00444FD0.unknown_04 = arg0->unknown_04;
    D_00444FD0.unknown_18 = ALIGN(arg0->unknown_18);
    D_00444FD0.unknown_0C = arg0->unknown_0C;
    D_00444FD0.unknown_10 = arg0->unknown_10;
    D_00444FD0.unknown_14 = arg0->unknown_14;
}
