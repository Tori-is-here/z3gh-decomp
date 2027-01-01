#include "common.h"

typedef struct Object {
    u8 pad_00[0x2C];
    u8 *volatile unknown_2C;
    u8 *unknown_30;
    u8 *unknown_34;
    u8 pad_38[0x8];
    volatile s32 unknown_40;
    u8 pad_44[0xCC];
    volatile s32 unknown_110;
} Object;

extern u8 *D_00439540;
extern s32 D_003DCCA4;

void func_00182370(Object *arg0)
{
    arg0->unknown_2C = D_00439540 + 0x1120;
    arg0->unknown_30 = D_00439540 + 0x1100;
    arg0->unknown_34 = D_00439540 + 0x1160;
    arg0->unknown_110 = D_003DCCA4;
    arg0->unknown_40 = D_003DCCA4;
}
