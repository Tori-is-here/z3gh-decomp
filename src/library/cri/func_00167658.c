#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    u8 pad_03[0x45];
} Object;

extern Object D_003C92D0[];

s32 func_00167658(void)
{
    s32 i;

    for (i = 0; i < 40; i++)
        if (D_003C92D0[i].unknown_00 == 1 && D_003C92D0[i].unknown_02 == 2)
            return 1;
    return 0;
}
