#include "common.h"

extern s32 D_003B890C;
extern volatile s32 D_003B8908;
extern u8 D_003B8910[];
extern u8 D_003B8D50[];
extern u8 D_003B9158[];
extern u8 D_003B9258[];
extern s32 D_003B9150;
extern s32 D_003B9278;
extern s32 D_003B927C;
extern s32 D_003B9280;
extern s32 D_003B9284;

void *memset(void *, s32, u32);

void func_00155818(void)
{
    D_003B8908;

    if (D_003B890C == 0) {
        memset(D_003B8910, 0, 0x440);
        memset(D_003B8D50, 0, 0x400);
        memset(D_003B9158, 0xFF, 0x100);
        memset(D_003B9258, 0, 32);
        D_003B9278 = 0;
        D_003B9150 = 0;
        D_003B927C = 0;
        D_003B9280 = 0;
        D_003B9284 = -1;
    }
    D_003B890C++;
}
