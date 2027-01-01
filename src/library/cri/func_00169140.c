#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    u8 pad_03[0x2D];
} Object;

extern Object D_003CA160[];

s32 func_00169140(void)
{
    s32 i;

    for (i = 0; i < 13; i++)
        if (D_003CA160[i].unknown_00 == 1 && D_003CA160[i].unknown_02 == 2)
            return 1;
    return 0;
}
