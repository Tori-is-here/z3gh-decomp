#include "common.h"

extern s32 D_0041CA20;
extern u8 D_0041CA30;

s32 func_00180030(s32, u32);

s32 func_00182190(void)
{
    if (D_0041CA20 != 0x5A5A5A5A)
        return func_00180030(0, 0xFF03FF02);
    if (D_0041CA30 != 4)
        for (;;)
            ((void (*)(void)) - 1)();
    return 0;
}
