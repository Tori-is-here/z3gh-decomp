#include "m2c_prelude.h"
void func_00145040(s32,s32,s32,s32);
void func_00145200(s32,s32,f32);
void func_001F2300(u8 *,s32);
void func_001F2510(u8 *);
void func_001F2700(u8 *,u8 *);
void func_0028D780(s32);
void func_0028DFB0(s32);
extern void func_002941B0(),func_002941C0(),func_00294200();
extern s32 D_004283F0,D_004283F4,D_004283F8;
extern u8 *D_00428410;
extern u8 *D_0042843C;
extern M2C_UNK *D_00428444;
extern u16 D_0058664E[],D_00586652[],D_005866B2[],D_00586706[],D_0058670A[],D_0058676A[];
extern u8 D_0046A5B0[];
extern s8 D_0046A5D7[];
extern s32 D_0046A650[];
extern f32 D_004960D0[];
extern void func_002901D0();
static inline void set_cb(u8 *obj, void (*p)()) { void (*q)(); if (p == 0) q = 0; else q = p; *(void (**)())(obj + 0x1c) = q; }
extern s8 D_0046A5C7[];
extern s8 D_0046A5D7[];
extern s32 D_0046A5B8[], D_0046A5C0[]; extern s8 D_0046A5C8[], D_0046A5C9[];
void func_0028FEF0(u8 *arg0)
{
    s32 keys;
    void (*cb)();
    func_0028D780(D_004283F4);
    keys = *D_0058664E | *D_00586706;
    if (keys & 0x1000) {
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 5, 0);
        }
        D_004283F8 = 2;
        func_0028DFB0(-1);
        set_cb(D_0042843C, func_002941C0);
        D_00428444 = func_002941B0;
        return;
    }
    if (keys & 0x4000) {
        if (D_004283F4 != 0) {
            func_00145200(0, 0, *D_004960D0);
            if (!(*D_004960D0 <= 0.0f)) {
                func_00145040(0, 0, 5, 0);
            }
            D_004283F8 = 2;
            func_0028DFB0(-1);
            set_cb(D_0042843C, func_002941C0);
            D_00428444 = func_002941B0;
        } else {
            func_00145200(0, 0, *D_004960D0);
            if (!(*D_004960D0 <= 0.0f)) {
                func_00145040(0, 0, 3, 0);
            }
            func_001F2300(D_00428410, 0xD6C0);
            func_001F2700((u8 *)D_0046A5B0, D_00428410);
            *((s64 *)D_0046A5B8) = *((s64 *)(((u8 *)D_0046A5B0) + 0xB8));
            *((s32 *)D_0046A5C0) = *((s32 *)(((u8 *)D_0046A5B0) + 0xAC));
            D_0046A5C9[0] = 0;
            D_0046A5C8[0] = 0;
            D_0046A5C7[0] = 0;
            func_001F2510(D_00428410);
            *D_0046A5D7 = -1;
            *D_0046A650 = 0;
            func_0028DFB0(3);
            set_cb(arg0, func_00294200);
            D_00428444 = (M2C_UNK *)func_002901D0;
            D_004283F0 = 0x78;
        }
    }
    keys = (*D_00586652 | *D_005866B2 | (*D_0058670A | *D_0058676A)) & 0x50;
    switch (keys) {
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
