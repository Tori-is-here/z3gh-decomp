#include "common.h"

typedef struct Object {
    u8 pad_00[0x38];
    s32 unknown_38;
    u8 pad_3C[0xC];
    s32 unknown_48;
    u8 pad_4C[0xCC];
    s32 unknown_118;
    u8 pad_11C[0x18];
    s32 unknown_134;
} Object;

void func_00177700(Object *arg0)
{
    s32 temp_v0;

    if (arg0->unknown_48 != 1) {
        temp_v0 = arg0->unknown_118;
        if (temp_v0 != 1) {
            if (temp_v0 != 2) {
                goto block_8;
            }
        }
    }
    arg0->unknown_38 = 1;
    return;
block_8:
    if (arg0->unknown_134 == 1) {
        arg0->unknown_38 = 3;
        return;
    }
    arg0->unknown_38 = 2;
}
