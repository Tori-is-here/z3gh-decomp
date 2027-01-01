#include "common.h"

typedef struct Object {
    u8 unknown_00;
    u8 unknown_01;
    u8 pad_02[0xE];
    u8 unknown_10;
    u8 unknown_11;
} Object;
s32 func_00150230(Object *arg0)
{
    if (arg0->unknown_00 == 0xB && arg0->unknown_01 == 0x77)
        return 1;
    if (arg0->unknown_00 == 0x77 && arg0->unknown_01 == 0xB)
        return 1;
    if (arg0->unknown_10 == 0xB && arg0->unknown_11 == 0x77)
        return 1;
    if (arg0->unknown_10 == 0x77 && arg0->unknown_11 == 0xB)
        return 1;
    return 0;
}
