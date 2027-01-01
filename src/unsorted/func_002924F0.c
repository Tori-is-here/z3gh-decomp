#include "m2c_prelude.h"
#include "task_callback.h"

extern s32 D_00427C58, D_004283EC, D_004283F4, D_004283F8, D_004283FC, D_00428404, D_00428408, *D_00428424;
extern void (*D_00428444)();
extern u16 D_0058664E[], D_00586652[], D_005866B2[], D_00586706[], D_0058670A[], D_0058676A[];
extern f32 D_004960D0[];
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_0028D780(s32);
extern s32 func_0031F3C0(s32, s32, s32);
extern void func_0028DFB0(s32);
extern void func_00293860(), func_00294200(), func_002928C0(), func_0028FEF0(), func_002941C0(),
    func_002941B0(), func_002916C0();

static inline void play_sound(s32 number)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, number, NULL);
}

/* Handles the buttons on a yes or no question: a direction switches the answer, one button confirms it
 * and another one goes back to the screen that the question came from. */
void func_002924F0(void *task)
{
    s32 buttons;
    u32 directions;

    func_0028D780(D_004283F4);

    buttons = D_0058664E[0] | D_00586706[0];
    if (!(buttons & 0x1000)) {
        if (buttons & 0x4000) {
            if (D_004283F4 == 0) {
                play_sound(3);
                if (func_0031F3C0(D_004283EC, 0, 1) != 0) {
                    func_0028DFB0(4);
                    set_task_callback(task, func_00294200);
                    D_004283F8 = 3;
                    D_00428444 = func_002928C0;
                    D_004283F4 = 1;
                } else {
                    D_00428404 = 0;
                    if (D_00428424 == 0) {
                        D_00428408 = 0;
                    } else {
                        D_00428408 = 1;
                    }
                    func_0028DFB0(0x20);
                    set_task_callback(task, func_00293860);
                }
                return;
            }
        } else {
            directions = (D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0])) & 0x50;
            switch (directions) {
            case 0x10:
            case 0x40:
                play_sound(2);
                D_004283F4 ^= 1;
                return;
                break;
            }
            return;
        }
    }
    play_sound(5);
    switch (D_00427C58) {
    case 0:
        func_0028DFB0(2);
        set_task_callback(task, func_00294200);
        D_00428444 = func_0028FEF0;
        D_004283F4 = 1;
        break;
    case 2:
        D_004283F8 = 2;
        func_0028DFB0(-1);
        set_task_callback(task, func_002941C0);
        D_00428444 = func_002941B0;
        break;
    case 4:
    case 5:
        func_0028DFB0(D_004283FC);
        set_task_callback(task, func_00294200);
        D_004283F4 = 0;
        D_00428404 = 0;
        D_00428408 = 0;
        D_00428444 = func_002916C0;
        break;
    }
}
