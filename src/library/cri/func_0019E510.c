#include "common.h"

typedef struct Sub {
    s32 words[11];
} Sub;

typedef struct Info {
    u8 pad_00[24];
    s32 unknown_18;
    s32 unknown_1C[8];
    Sub total_3C;
    Sub total_68;
    Sub total_94;
    Sub total_C0;
    Sub total_EC;
    Sub total_118;
    s32 unknown_144;
    s32 unknown_148;
    s32 unknown_14C;
    s32 unknown_150;
    s32 unknown_154;
    s32 unknown_158;
    s32 unknown_15C;
    s32 unknown_160[32];
    s32 unknown_1E0;
    s32 unknown_1E4;
    s32 unknown_1E8;
    s32 unknown_1EC;
    s32 unknown_1F0[32];
    s32 unknown_270;
    s32 unknown_274;
    s32 unknown_278;
    s32 unknown_27C;
    s32 unknown_280;
    s32 unknown_284;
    s32 unknown_288;
    s32 unknown_28C;
    s32 unknown_290;
    s32 unknown_294;
    s32 unknown_298;
    volatile s32 unknown_29C;
    s32 unknown_2A0;
    s32 unknown_2A4;
    s32 unknown_2A8;
    s32 unknown_2AC;
    s32 unknown_2B0;
    f32 unknown_2B4;
    s32 unknown_2B8;
    f32 unknown_2BC;
    volatile s32 unknown_2C0;
    s32 unknown_2C4;
    s32 unknown_2C8;
    volatile s32 unknown_2CC;
    volatile s32 unknown_2D0;
    volatile s32 unknown_2D4;
    s32 unknown_2D8;
    volatile s32 unknown_2DC;
} Info;

void func_0019F508(void *, void *, s32);
void func_0019E760(void *);
void func_0019E718(Sub *, s32);
void D_0019EF50(void);
void D_0019EF98(void);
void D_0019EFF8(void);
void D_0019F018(void);

void func_0019E510(void *arg0, Info *arg1)
{
    s32 i;

    func_0019F508(arg0, D_0019EF50, 0);
    func_0019F508(arg0, D_0019EF98, 1);
    func_0019F508(arg0, 0, 2);
    func_0019F508(arg0, D_0019EFF8, 3);
    func_0019F508(arg0, 0, 4);
    func_0019F508(arg0, D_0019F018, 5);
    arg1->unknown_18 = 0;
    func_0019E760(arg1->unknown_1C);
    func_0019E718(&arg1->total_C0, 0);
    func_0019E718(&arg1->total_3C, 0x7FFFFFFF);
    func_0019E718(&arg1->total_68, -1);
    func_0019E718(&arg1->total_94, -1);
    func_0019E718(&arg1->total_EC, -1);
    func_0019E718(&arg1->total_118, 0x7FFFFFFF);
    arg1->unknown_144 = 0;
    arg1->unknown_148 = 0;
    arg1->unknown_14C = -1;
    arg1->unknown_150 = -1;
    arg1->unknown_154 = 0;
    arg1->unknown_158 = 0;
    arg1->unknown_15C = 0;
    for (i = 0; i < 32; i++)
        arg1->unknown_160[i] = 0;
    arg1->unknown_1E0 = 1;
    arg1->unknown_1E4 = 0;
    arg1->unknown_1E8 = 0;
    arg1->unknown_1EC = 0;
    for (i = 0; i < 32; i++)
        arg1->unknown_1F0[i] = 0;
    arg1->unknown_2D8 = -1;
    arg1->unknown_270 = -5;
    arg1->unknown_274 = 1;
    arg1->unknown_278 = -5;
    arg1->unknown_27C = 1;
    arg1->unknown_280 = -1;
    arg1->unknown_284 = 1;
    arg1->unknown_288 = -5;
    arg1->unknown_28C = 0x7FFFFFFF;
    arg1->unknown_290 = 0;
    arg1->unknown_294 = 0x7FFFFFFF;
    arg1->unknown_298 = 0;
    arg1->unknown_29C = 0;
    arg1->unknown_2A0 = 1000;
    arg1->unknown_2A4 = 0;
    arg1->unknown_2A8 = 0;
    arg1->unknown_2AC = 1;
    arg1->unknown_2B0 = 100;
    arg1->unknown_2B4 = -1.0f;
    arg1->unknown_2B8 = 0;
    arg1->unknown_2BC = -1.0f;
    arg1->unknown_2C0 = -1;
    arg1->unknown_2C4 = arg1->unknown_29C;
    arg1->unknown_2C8 = 0;
    arg1->unknown_2CC = -5;
    arg1->unknown_2D0 = 0;
    arg1->unknown_2D4 = 1;
    arg1->unknown_2DC = 0;
}
