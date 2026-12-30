/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_old_002E9BF0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed short s16;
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
extern Task *g_mode_reset_word_00428530;
extern Obj *D_004281D0;
extern Obj *D_004281D4;
extern Obj *D_004281D8;
extern Obj *D_004281DC;
extern void release_file_request(Obj *, s32);
void func_002F4110(void);
void func_002F42C0(void)
{
    Task *t;
    if (3 != D_004281D0->f4 || D_004281D4->f4 != 3 || D_004281D8->f4 != 3) {
        return;
    }
    if (D_004281DC->f4 != 3) {
        return;
    }
    release_file_request(D_004281D0, 0);
    D_004281D0 = NULL;
    g_mode_reset_word_00428530->step = 0;
    t = g_mode_reset_word_00428530;
    TASK_SETFUNC(t, func_002F4110);
}
