#include "common.h"

void ADXT_DestroyAll(void);
void *memset(void *, s32, u32);

extern s32 D_003B890C;
extern s32 D_003B8910;
extern s32 D_003B8D50;
extern s32 D_003B9150;
extern s32 D_003B9158;
extern s32 D_003B9258;
extern s32 D_003B9278;
extern s32 D_003B927C;
extern s32 D_003B9280;
extern s32 D_003B9284;

void func_001558E0(void)
{
    s32 temp_v0;

    temp_v0 = D_003B890C - 1;
    D_003B890C = temp_v0;
    if (temp_v0 == 0) {
        ADXT_DestroyAll();
        D_003B9284 = -1;
        D_003B9280 = 0;
        D_003B927C = 0;
        D_003B9150 = 0;
        D_003B9278 = 0;
        memset(&D_003B9258, 0, 0x20);
        memset(&D_003B9158, 0xFF, 0x100);
        memset(&D_003B8D50, 0, 0x400);
        memset(&D_003B8910, 0, 0x440);
    }
}
