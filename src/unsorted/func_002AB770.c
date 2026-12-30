#include "m2c_prelude.h"

extern M2C_UNK func_002AB7F0[];
extern u8 *D_00428480;
extern M2C_UNK D_0058664E[];
extern s8 D_0046A5D6[];

s32 func_002AB770(u8 *arg0)
{
    M2C_UNK new_var;
    s32 result;
    *((M2C_UNK **)(((s32 *)arg0) + 0x4)) = func_002AB7F0;
    new_var = *(D_0058664E + *D_0046A5D6 * 0x2E) & 0xFFFFu & 0xFFFFu & 0xFFFFu & 0xFFFFu & 0xFFFFu;
    if (*((s32 *)(D_00428480 + 0x14)) & 0x8000 && new_var & 8) {
        result = 1;
    } else {
        result = 3;
    }
    return result;
}
