#include "m2c_prelude.h"
void func_00145040(s32,s32,s32,s32);
void func_00145200(s32,s32,f32);
s32 func_0031F3C0(s32,s32,s32);
void func_0028D780(s32);
void func_0028DFB0(s32);
extern void func_00294200();
extern void func_0028F600();
extern void func_002941B0();
extern void func_002941C0();
#define func_002941B0 func_002941B0
#define func_002941C0 func_002941C0
extern s32 D_004283EC;
extern s32 D_004283F4;
extern s32 D_004283F8;
extern u8 *D_0042843C;
extern M2C_UNK *D_00428444;
extern u16 D_0058664E[], D_00586652[], D_005866B2[], D_00586706[], D_0058670A[], D_0058676A[];
extern f32 D_004960D0[];
extern void func_0028FAD0();

void func_0028FC50(u8 *arg0)
{
    u8 *dest;
    M2C_UNK *p4;
    M2C_UNK *p;
    M2C_UNK *p2;
    M2C_UNK *p3;
    s32 buttons;
    s32 nav;
    func_0028D780(D_004283F4);
    buttons = *D_0058664E | *D_00586706;
    if (buttons & 0x1000) {
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 5, 0);
        }
        D_004283F8 = 2;
        func_0028DFB0(-1);
        dest = D_0042843C;
        if (func_002941C0 == 0) {
            p = 0;
        } else {
            p = func_002941C0;
        }
        *((M2C_UNK **)(dest + 0x1C)) = p;
        D_00428444 = func_002941B0;
        return;
    }
    if (buttons & 0x4000) {
        if (D_004283F4 != 0) {
            func_00145200(0, 0, *D_004960D0);
            if (!(*D_004960D0 <= 0.0f)) {
                func_00145040(0, 0, 5, 0);
            }
            D_004283F8 = 2;
            func_0028DFB0(-1);
            dest = D_0042843C;
            if (func_002941C0 == 0) {
                p2 = 0;
            } else {
                p2 = func_002941C0;
            }
            *((M2C_UNK **)(dest + 0x1C)) = p2;
            D_00428444 = func_002941B0;
        } else {
            func_00145200(0, 0, *D_004960D0);
            if (!(*D_004960D0 <= 0.0f)) {
                func_00145040(0, 0, 3, 0);
            }
            if (func_0031F3C0(D_004283EC, 0, 1)) {
                func_0028DFB0(4);
                if (func_00294200 == 0)
                    p4 = 0;
                else
                    p4 = func_00294200;
                *((M2C_UNK **)(arg0 + 0x1C)) = p4;
                D_00428444 = func_0028F600;
            } else {
                func_0028DFB0(0x20);
                if (func_0028FAD0 == 0) {
                    p3 = 0;
                } else {
                    p3 = func_0028FAD0;
                }
                *((M2C_UNK **)(arg0 + 0x1C)) = p3;
            }
            return;
        }
        return;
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
}
