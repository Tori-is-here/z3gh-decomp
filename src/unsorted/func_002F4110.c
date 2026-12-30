/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_old_002E9BF0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#define TASK_SETFUNC(t, f) ((t)->func = ((f) == NULL) ? NULL : (f))
typedef void (*TaskFunc)(void);
typedef struct Task {
    char pad0[0x1C];
    TaskFunc func;
    char pad20[0x10];
    s32 step;
} Task;
typedef struct Obj {
    char pad0[4];
    s16 f4;
    char pad6[0x42];
    s32 f48;
    char pad4C[8];
    s32 f54;
} Obj;
typedef s32 IVECTOR[4] __attribute__((aligned(16)));
typedef struct ObjArg5 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} ObjArg5;
extern Task *g_mode_reset_word_00428530;
extern s8 D_00428534;
extern Obj *D_004281D4;
extern Obj *D_004281D8;
extern Obj *D_004281DC;
extern s32 D_00427FA8;
extern s32 D_00586640[];
extern s32 D_005866F8[];
extern u16 D_0058664C[];
extern u16 D_00586704[];
extern void func_00144CA0(ObjArg5 *);
extern void func_00144B50(s32 *);
extern void func_00144E30(s32, s32);
extern void release_file_request(Obj *, s32);
void func_002F40B0(void);
void func_002F4110(void) {
    s32 *step = &g_mode_reset_word_00428530->step;
    Task *t;

    switch (*step) {
    case 0: {
        ObjArg5 a5;

        a5.f0 = 0;
        a5.f8 = D_004281D4->f48;
        a5.f10 = D_004281D4->f54;
        a5.f4 = D_004281D8->f48;
        a5.fC = D_004281D8->f54;
        func_00144CA0(&a5);
        (*step)++;
        break;
    }
    case 1:
        if (D_00427FA8 == 0) {
            IVECTOR a3;

            a3[0] = 0;
            a3[1] = D_004281DC->f48;
            a3[2] = D_004281DC->f54;
            func_00144B50(a3);
            (*step)++;
        }
        break;
    case 2:
        if (D_00427FA8 == 0) {
            func_00144E30(9, 0);
            release_file_request(D_004281D4, 0);
            release_file_request(D_004281D8, 0);
            release_file_request(D_004281DC, 0);
            D_004281D4 = NULL;
            D_004281D8 = NULL;
            D_004281DC = NULL;
            (*step)++;
    case 3:
            if (D_00586640[0] != 2 && D_005866F8[0] != 2) {
                if (((D_0058664C[0] | D_00586704[0]) & 0x5000) == 0x5000) {
                    D_00428534 = 1;
                }
                t = g_mode_reset_word_00428530;
                TASK_SETFUNC(t, func_002F40B0);
            }
        }
        break;
    }
}
