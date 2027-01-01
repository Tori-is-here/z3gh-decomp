#include "common.h"

typedef struct Object {
    u8 pad_00[0xD98];
    s32 unknown_D98;
    s32 unknown_D9C;
    s32 unknown_DA0;
    s32 unknown_DA4;
    s32 unknown_DA8;
    s32 unknown_DAC;
    s32 unknown_DB0;
    s32 unknown_DB4;
    s32 unknown_DB8;
    s32 unknown_DBC;
    s32 unknown_DC0;
    s32 unknown_DC4;
} Object;

void func_0017CD68(void *, s32, u32);
void func_0019D0B0(void *);

void func_0019D040(Object *arg0)
{
    func_0017CD68(arg0, 0, 0x372);
    func_0019D0B0(arg0);
    arg0->unknown_D98 = 0;
    arg0->unknown_D9C = 0;
    arg0->unknown_DA0 = -8;
    arg0->unknown_DA4 = 1;
    arg0->unknown_DA8 = -1;
    arg0->unknown_DAC = -1;
    arg0->unknown_DB0 = 0;
    arg0->unknown_DB4 = 0;
    arg0->unknown_DB8 = -8;
    arg0->unknown_DBC = 1;
    arg0->unknown_DC0 = 0;
    arg0->unknown_DC4 = -1;
}
