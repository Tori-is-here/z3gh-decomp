#include "common.h"

void *memset(void *, s32, u32);

extern s32 D_003D9B00;
extern s32 D_003D9B20;
extern s32 D_00439460;
extern s32 D_00439468;
extern s32 D_00439478;

void func_00171D68(void)
{
    s32 *var_v1;
    s32 var_v0;

    memset(&D_003D9B20, 0, 0x20);
    memset(&D_00439460, 0, 8);
    memset(&D_00439468, 0, 8);
    var_v1 = &D_003D9B00;
    var_v0 = 5;
    do {
        var_v0 -= 1;
        *var_v1 = 0;
        var_v1 = (s32 *)((u8 *)var_v1 + 4);
    } while (var_v0 >= 0);
    D_00439478 = 0;
}
