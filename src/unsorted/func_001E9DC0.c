#include "m2c_prelude.h"

s32 func_00239DD0();
s32 func_002D44B0();
extern u8 *D_00428160;

s32 func_001E9DC0(void *arg0)
{
    u8 *base;
    s16 t;
    s32 r;
    base = D_00428160;
    if (*((s8 *)(base + ((s8 *)arg0)[6] * 0x2030 + 0x2828)) < 2) {
        return -1;
    }
    t = *((s16 *)(base + 0x7E2));
    switch (t) {
    case 3:
        if (*((s8 *)(base + 0x89b7)) != 3) {
            return -2;
        }
        break;

    case 4:
        r = func_002D44B0(arg0);
        if (r != -3) {
            return r;
        }
        break;
    }

    return func_00239DD0(arg0);
}
