#include "common.h"

extern volatile s32 D_003D9AF4;
extern s32 D_00439470[];
void *memset(void *, s32, u32);
extern s32 D_003D9B00[6];
extern u8 D_003D9B20[0x20];
extern u8 D_00439460[8];
extern u8 D_00439468[8];
extern s32 D_00439478;
void func_00171D68(void)
{
    s32 i;
    s32 *value;
    memset(D_003D9B20, 0, 0x20);
    memset(D_00439460, 0, 8);
    memset(D_00439468, 0, 8);
    value = D_003D9B00;
    for (i = 5; i >= 0; i--)
        *value++ = 0;
    D_00439478 = 0;
}
void func_00171E28(void)
{
    D_003D9AF4--;
    if (D_003D9AF4 != 0)
        return;
    func_00171D68();
    memset(D_00439470, 0, 8);
}
