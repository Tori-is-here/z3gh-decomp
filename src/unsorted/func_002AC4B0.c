#include "m2c_prelude.h"

extern s8 *D_004284A4;
static inline s8 current_state(void)
{
    if (D_004284A4 == 0)
        return 0;
    return D_004284A4[0xC];
}
s32 func_002AC4B0(void)
{
    return current_state() < 2 ? 3 : 1;
}
