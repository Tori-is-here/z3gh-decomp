#include "m2c_prelude.h"

extern u8 D_0046A5B0[];
extern s64 D_0046A630[];
typedef struct Block {
    u128 a;
    u128 b;
} Block;
void func_002F3030(u8 *profile)
{
    u8 *settings = D_0046A5B0;
    if (*(s64 *)(profile + 0x10) == *D_0046A630 && *(s64 *)(profile + 0x18) == *(s64 *)(settings + 0x88)) {
        *(Block *)(profile + 0x10) = *(Block *)(settings + 0x80);
        *(s32 *)(profile + 0x30) = *(s32 *)(settings + 0xA0);
    }
}
