#include "m2c_prelude.h"

extern u8 **D_004284E8;

s32 func_002D3440(void)
{
    u8 *base;
    u8 *p;
    s32 i;
    s32 last;
    u8 *e;
    s32 count;
    count = 0;
    p = *D_004284E8;
    i = *((s32 *)(p + 0x1760));
    base = p + 0x1360;
    last = *((s32 *)(p + 0x175C));
    while (i != *((s32 *)(p + 0x1758))) {
        e = *((u8 **)(base + i * 0x10 + 0x204));
        if (e != 0 && *((s16 *)(e + 2)) != 8) {
            count++;
        }
        if (i == last) {
            break;
        }
        i = i + 1 & 0x1F;
    }

    return count >= 4;
}
