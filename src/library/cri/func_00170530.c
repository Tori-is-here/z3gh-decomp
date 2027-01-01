#include "common.h"

extern u8 D_003D8DA0[];

void func_00170530(s32 arg0, u8 *arg1)
{
    arg1[6] = D_003D8DA0[arg0 & 15];
    arg0 >>= 4;
    arg1[5] = D_003D8DA0[arg0 & 15];
    arg0 >>= 4;
    arg1[4] = D_003D8DA0[arg0 & 15];
    arg0 >>= 4;
    arg1[3] = D_003D8DA0[arg0 & 15];
    arg0 >>= 4;
    arg1[2] = D_003D8DA0[arg0 & 15];
    arg0 >>= 4;
    arg1[1] = D_003D8DA0[arg0 & 15];
    arg0 >>= 4;
    arg1[0] = D_003D8DA0[arg0 & 15];
}
