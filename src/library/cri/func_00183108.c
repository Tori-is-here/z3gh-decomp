#include "common.h"

extern s32 D_003DD218;
extern s32 D_003DD21C;
extern s32 D_003DD220[];

void func_00183108(s32 arg0, s32 arg1, s32 *arg2)
{
    s32 i;
    D_003DD218 = arg0;
    D_003DD21C = arg1;

    for (i = 0; i < arg0; i++)
        D_003DD220[i] = arg2[i];
}
