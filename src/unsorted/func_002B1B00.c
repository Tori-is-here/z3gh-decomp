#include "m2c_prelude.h"

extern f32 D_004284B8[2];
extern f32 D_004284C0;
s32 func_002B1B00(s32 **state)
{
    s32 *arguments = *state;
    if (arguments[3] != 3)
        D_004284B8[arguments[0]] += D_004284C0;
    return 3;
}
