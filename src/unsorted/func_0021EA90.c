#include "m2c_prelude.h"

extern s32 D_00427A04;

s32 func_0021EA90(s32 arg0)
{
    u8 *own = ((u8 *)D_00427A04) + arg0 * 0x1e0;
    u8 *peer = ((u8 *)D_00427A04) + (arg0 ^ 1) * 0x1e0;
    s16 a;
    s16 b;
    if (arg0 == -1)
        return -1;
    a = *((s16 *)(own + 0x3E));
    if (a == -1)
        return -1;
    if (a & 1) {
        b = *((s16 *)(peer + 0x3E));
        if (b == -1 || !(b & 1))
            return 1;
    } else {
        b = *((s16 *)(peer + 0x3E));
        if (b == -1 || b & 1)
            return 0;
    }
    if (a < b)
        return 0;
    return 1;
}
