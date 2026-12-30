/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/mc_opr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern f32 D_004960D0[];
extern void func_00145200(s32, s32, f32);
extern void func_00145040(s32, s32, s32, s32);
extern s32 D_004285F8;
extern s32 D_004285FC;
extern s32 D_004283EC;
extern s32 D_004283F4;
extern s32 D_004283F8;
extern s32 D_00428444;
s32 func_0031F3C0(s32, s32, s32);
extern void func_0028D780(s32);
extern void func_0028DFB0(s32);
void func_002941B0(void);
void func_002941C0(u8 *arg0);
typedef struct McTask {
    u8 pad0[0x1C];
    void *func;  
} McTask;
#define MC_SETFUNC(t, f) (((McTask *)(t))->func = ((f) == NULL) ? NULL : (void *)(f))
#define MC_SE(n)                                  \
    func_00145200(0, 0, D_004960D0[0]);      \
    if (!(D_004960D0[0] <= 0.0f)) {               \
        func_00145040(0, 0, (n), 0);             \
    }
#if 0
void func_0028D780(s32 n);
#endif
void func_0028DFB0(s32 arg0);
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern u16 D_00586652[];
extern u16 D_005866B2[];
extern u16 D_0058670A[];
extern u16 D_0058676A[];
void func_0028E970(u8 *arg0);
void func_0028EAE0(u8 *arg0);
void func_0028E330(u8 *arg0) {
    s32 pad;

    switch (D_004285F8) {
    case 2:
        switch (D_004285FC) {
        case 0:
            break;
        case -1:
        case -2:
            func_0028DFB0(0x20);
            MC_SETFUNC(arg0, func_0028E970);
            return;
        case -5:
        default:
            func_0028DFB0(5);
            break;
        }
        break;
    case 3:
        MC_SETFUNC(arg0, func_0028EAE0);
        return;
    }
    func_0031F3C0(D_004283EC, 0, 0);
    func_0028D780(D_004283F4);
    if ((D_0058664E[0] | D_00586706[0]) & 0x4000) {
        if (D_004283F4 != 0) {
            MC_SE(5);
            return;
        }
        MC_SE(3);
        func_0028DFB0(-1);
        MC_SETFUNC(arg0, func_002941C0);
        D_00428444 = (s32)func_002941B0;
        D_004283F8 = 1;
        return;
    }
    pad = ((D_00586652[0] | D_005866B2[0]) | (D_0058670A[0] | D_0058676A[0])) & 0x50;
    switch (pad) {
    case 0x10:
    case 0x40:
        MC_SE(2);
        D_004283F4 ^= 1;
        break;
    default:
        return;
    }
}
