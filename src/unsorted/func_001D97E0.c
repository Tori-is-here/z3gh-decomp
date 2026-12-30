#include "m2c_prelude.h"

extern u8 *D_00428160;

void func_001D97E0(u8 *arg0)
{
    u8 *base = D_00428160;
    s32 i;
    u8 *p;
    if (*((s32 *)(base + 0x8938)) == 4) {
        i = 0;
        if (i < *((s32 *)(base + 0x8918))) {
            p = base;
            do {
                if (*((s8 *)(p + 0x2828)) != -1) {
                    *(p + 0x2828) = 2;
                }
                if (*((s16 *)(p + 0x14DC)) == 0xF && *((s16 *)(p + 0x14E4)) == 0) {
                    *((s16 *)(p + 0x14E2)) = 0;
                }
                i++;
                p += 0x2030;
            } while (i < *((s32 *)(base + 0x8918)));
        }
    }
    *((s8 *)(arg0 + 0x1843)) = -1;
    *((s32 *)(arg0 + 0x1844)) = 0;
}
