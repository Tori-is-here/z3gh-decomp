#include "m2c_prelude.h"
void func_00145200(s32, s32, f32);
void func_00145040(s32, s32, s32, s32);
s32 func_0031F3C0(s32, s32, s32);
void func_0028D780(s32);
void func_0028DFB0(s32);
extern M2C_UNK func_002941B0[], func_002941C0[], func_00294200[];
extern s32 D_00427C58, D_004283EC, D_004283F4, D_004283F8, D_004283FC, D_00428404, D_00428408;
extern M2C_UNK *D_00428444;
extern u16 D_0058664E[], D_00586652[], D_005866B2[], D_00586706[], D_0058670A[], D_0058676A[];
extern f32 D_004960D0[];
extern M2C_UNK func_0028FEF0[], func_002916C0[], func_002928C0[], func_00293860[];
void func_00293570(u8 *arg0)
{
    M2C_UNK *p;
    M2C_UNK *p2;
    M2C_UNK *p3;
    M2C_UNK *p4;
    M2C_UNK *p5;
    s32 buttons;
    s32 nav;
    func_0028D780(D_004283F4);
    buttons = *D_0058664E | *D_00586706;
    if (!(buttons & 0x1000)) {
        if (buttons & 0x4000) {
            if (D_004283F4 == 0) {
                func_00145200(0, 0, *D_004960D0);
                if (!(*D_004960D0 <= 0.0f)) {
                    func_00145040(0, 0, 3, 0);
                }
                if (func_0031F3C0(D_004283EC, 0, 1)) {
                    func_0028DFB0(4);
                    if (func_00294200 == 0)
                        p = 0;
                    else
                        p = func_00294200;
                    *((M2C_UNK **)(arg0 + 0x1C)) = p;
                    D_004283F8 = 3;
                    D_00428444 = func_002928C0;
                    D_004283F4 = 1;
                } else {
                    D_00428408 = 1;
                    D_00428404 = 0;
                    func_0028DFB0(0x20);
                    p2 = func_00293860;
                    if (((s32)func_00293860) == 0) {
                        p2 = 0;
                    }
                    *((M2C_UNK **)(arg0 + 0x1C)) = p2;
                }
                return;
            }
            goto block_22;
        }
        nav = (*D_00586652 | *D_005866B2 | (*D_0058670A | *D_0058676A)) & 0x50;
        switch (nav) {
        case 0x10:

        case 0x40:
            func_00145200(0, 0, *D_004960D0);
            if (!(*D_004960D0 <= 0.0f)) {
                func_00145040(0, 0, 2, 0);
            }
            D_004283F4 ^= 1;
            break;

        default:
            return;
        }

        return;
    }
block_22:
    func_00145200(0, 0, *D_004960D0);

    if (!(*D_004960D0 <= 0.0f)) {
        func_00145040(0, 0, 5, 0);
    }
    switch (D_00427C58) {
    case 0:
        func_0028DFB0(2);
        if (func_00294200 == 0)
            p3 = 0;
        else
            p3 = func_00294200;
        *((M2C_UNK **)(arg0 + 0x1C)) = p3;
        D_00428444 = func_0028FEF0;
        D_004283F4 = 1;
        break;

    case 2:
        D_004283F8 = 2;
        func_0028DFB0(-1);
        if (func_002941C0 == 0)
            p4 = 0;
        else
            p4 = func_002941C0;
        *((M2C_UNK **)(arg0 + 0x1C)) = p4;
        D_00428444 = func_002941B0;
        break;

    case 4:

    case 5:
        func_0028DFB0(D_004283FC);
        if (func_00294200 == 0)
            p5 = 0;
        else
            p5 = func_00294200;
        *((M2C_UNK **)(arg0 + 0x1C)) = p5;
        D_004283F4 = 0;
        D_00428404 = 0;
        D_00428444 = func_002916C0;
        D_00428408 = 0;
    }
}
