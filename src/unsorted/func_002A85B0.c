#include "m2c_prelude.h"

u32 advance_pseudorandom_state(s32);
extern s8 D_0049C020[];
extern s8 D_0049D284[];
extern s8 D_004C6F10[];

s32 func_002A85B0(void)
{
    s32 choices[7];
    s8 *base = D_0049C020;
    u32 count = 0;
    s32 i = 0;
    s32 *next;
    s32 offset = *D_004C6F10 * 0x1210;
    s32 bits = D_0049D284[offset] & 0x7F;
    u32 pick;
    do {
        next = choices + count;
        if (!(bits & 1 << i)) {
            *next = i;
            count++;
        }
        i++;
    } while (i < 7);
    pick = advance_pseudorandom_state(3) % count;
    base[offset + 0x1264] |= 1 << choices[pick];
    return choices[pick];
}
