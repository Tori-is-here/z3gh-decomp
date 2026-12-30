#include "m2c_prelude.h"

void * allocate_pool_block();
M2C_UNK memset_00125858();
M2C_UNK release_pool_block();
extern char D_004261A0[];
extern void *D_00428480;
extern s8 D_0049C020[];
extern s8 D_004C6F10[];

void func_002AF560(void)
{
    s8 *base;
    s8 *p;
    if (D_00428480 != 0) {
        release_pool_block(D_00428480);
        D_00428480 = 0;
    }
    D_00428480 = allocate_pool_block(0x150, 0, D_004261A0, 0xD49);
    memset_00125858(D_00428480, 0, 0x150);
    base = D_00428480;
    p = D_0049C020 + D_004C6F10[0] * 0x1210;
    *((s32 *)(base + 0x130)) = -1;
    *((s32 *)(base + 0x134)) = *(p + 0x1261);
    *((s32 *)(base + 0x138)) = *(p + 0x1262);
    *((s32 *)(base + 0x13C)) = *(p + 0x1263);
    *((s32 *)(base + 0x140)) = -1;
    *((s32 *)(base + 0x124)) = -1;
    *((s32 *)(base + 0xFC)) = 0;
    *((s32 *)(base + 0xF8)) = 0;
    *((s32 *)(base + 0x100)) = -1;
    *((s32 *)(base + 0x110)) = 0;
    *((s32 *)(base + 0x104)) = -1;
    *((s32 *)(base + 0x114)) = 0;
    *((s32 *)(base + 0x108)) = -1;
    *((s32 *)(base + 0x118)) = 0;
    *((s32 *)(base + 0x10C)) = -1;
    *((s32 *)(base + 0x11C)) = 0;
    base = D_00428480;
    if (base != NULL) {
        *((s32 *)(base + 0x40)) = 0;
        *((s32 *)(base + 0x4C)) = 0;
        *((s32 *)(base + 0x50)) = 0;
        *((s32 *)(base + 0x54)) = 0;
        *((s32 *)(base + 0x58)) = 0;
        *((s32 *)(base + 0x5C)) = 0;
        *((f32 *)(base + 0x60)) = 10.0f;
        *((s32 *)(base + 0x64)) = 0;
        *((s32 *)(base + 0x68)) = 0;
    }
}
