#include "mode_exit.h"
/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/btb_draw.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#define TASK_SETFUNC(t, f) ((t)->func = ((f) == NULL) ? NULL : (f))
typedef struct Task Task;
typedef void (*TaskFunc)(Task *);
struct Task {
    char pad0[0x1C];
    TaskFunc func;
};
extern void func_002CC2A0(void);
extern s8 D_0046A5B0[];
extern s8 D_0046A5B1[];
extern s32 global_flag_004281E8;
extern s32 g_fade_ready_004281EC;
extern s32 g_mode_runtime_reset_word_004281F0;
extern s32 D_004281F4;
extern void func_old_001EA740(s32);
extern void dispatch_game_mode_5_transition_callback(Task *);
extern void follow_mode_0x11_request(Task *);
void follow_mode_0x11_request(Task *t);
void advance_mode_0x10_handoff(Task *t)
{
    if (!leave_mode_if_requested()) {
        if (global_flag_004281E8 != 0) {
            global_flag_004281E8 = 0;
            g_fade_ready_004281EC = 0;
            D_0046A5B0[0] = g_mode_runtime_reset_word_004281F0;
            g_mode_runtime_reset_word_004281F0 = D_004281F4;
            D_004281F4 = -1;
            switch (D_0046A5B0[0]) {
            case 5:
                D_0046A5B1[0] = 0;
                TASK_SETFUNC(t, dispatch_game_mode_5_transition_callback);
                break;

            case 0x11:
                TASK_SETFUNC(t, follow_mode_0x11_request);
                break;
            }

            func_002CC2A0();
        }
    }
}
