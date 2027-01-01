#include "common.h"

extern s32 D_003D8DB8[];

s32 func_001705C8(const char *arg0)
{
    s32 value = D_003D8DB8[arg0[0]];

    value = value * 16 + D_003D8DB8[arg0[1]];
    value = value * 16 + D_003D8DB8[arg0[2]];
    value = value * 16 + D_003D8DB8[arg0[3]];
    value = value * 16 + D_003D8DB8[arg0[4]];
    value = value * 16 + D_003D8DB8[arg0[5]];
    value = value * 16 + D_003D8DB8[arg0[6]];
    return value;
}
