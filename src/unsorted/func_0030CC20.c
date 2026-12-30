/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_old_00301530.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern u8 *D_00428554;
extern void func_002A4390(s32, f32);
extern s32 func_002A4EB0(s32);
extern void func_002A4CE0(s32);
extern void func_002A47A0(s32, s32, s32, f32, f32);
extern s8 D_0057E940[];
extern s16 D_00422B30[];
extern f32 D_004960D0[];
extern void func_00145200(s32, s32, f32);
extern void func_00145040(s32, s32, s32, s32);
void func_0030C3C0(u8 *t);
void func_0030CB10(u8 *t);
void func_0030CC20(u8 *t) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (func_002A4EB0(*(s32 *)(D_00428554 + i * 4 + 0x74)) == 0) {
            return;
        }
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            func_002A4CE0(*(s32 *)(D_00428554 + j * 4 + 0x74));
            func_002A47A0(*(s32 *)(D_00428554 + j * 4 + 0x74),
                          D_00422B30[*(s16 *)(D_00428554 + D_0057E940[0x6250 + j] * 0x14 + 0x2F4)], 1, 1.0f, 0.0f);
            func_002A4390(*(s32 *)(D_00428554 + j * 4 + 0x74), 1.0f);
        }
    }
    {
        u8 *m = *(u8 **)(D_00428554 + 0x40);
        *(void **)(m + 0x1C) = (func_0030C3C0 == NULL) ? NULL : (void *)func_0030C3C0;
    }
    *(void **)(t + 0x1C) = (func_0030CB10 == NULL) ? NULL : (void *)func_0030CB10;
    func_00145200(1, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f)) {
        func_00145040(1, 0, 5, 0);
    }
}
