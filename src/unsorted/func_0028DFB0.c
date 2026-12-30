/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/mc_opr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern void func_0028DFB0(s32);
typedef struct McTask {
    u8 pad0[0x1C];
    void *func;  
} McTask;
#define MC_SETFUNC(t, f) (((McTask *)(t))->func = ((f) == NULL) ? NULL : (void *)(f))
extern s32 D_00428438;
extern f32 D_0055EC00[];
extern void *D_00428440;
extern f32 D_00428434;
extern void func_00294240(u8 *);
extern s32 func_00293C00();
extern void func_002942B0(u8 *);
void func_0028DFB0(s32 arg0) {
    D_00428438 = arg0;
    if (arg0 != -1) {
        switch (arg0) {
        case 9:
        case 0xE:
        case 0x13:
        case 0x1C:
        case 0x14:
        case 0x16:
        case 0x17:
        case 0x18:
            D_0055EC00[0] = 0.75f;
            D_0055EC00[1] = 0.25f;
            D_0055EC00[2] = 0.25f;
            D_0055EC00[3] = 0.5f;
            break;
        default:
            D_0055EC00[0] = 0.0f;
            D_0055EC00[1] = 0.75f;
            D_0055EC00[2] = 0.25f;
            D_0055EC00[3] = 0.5f;
            break;
        }
    }
    if (arg0 < 0) {
        { McTask *t = D_00428440; MC_SETFUNC(t, func_00294240); }
    } else if (D_00428434 == 1.0f) {
        { McTask *t = D_00428440; MC_SETFUNC(t, func_00293C00); }
    } else {
        { McTask *t = D_00428440; MC_SETFUNC(t, func_002942B0); }
    }
}
