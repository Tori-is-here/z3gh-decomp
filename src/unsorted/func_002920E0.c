#include "m2c_prelude.h"
#include "task_callback.h"
extern s32 g_card_status, D_00427C58, D_004283EC, D_00428448, D_00428400;
extern u8 *D_00428410;
extern const char D_00422EA0[], D_00423010[], D_00422F90[];
extern u8 D_0055EA80[];
extern s32 func_0031F950(s32, s32, const char *, void *, u32);
extern s32 func_0031F500(s32, s32, const char *, void *, s32);
extern void func_0028DFB0(s32);
extern void func_00291D70(), func_00291E70(), func_00290B20(), func_00290DC0(), func_00290C60();

void func_002920E0(void *task)
{
    switch (g_card_status) {
    case 2:
        break;
    case 3:
        set_task_callback(task, func_00291D70);
        D_00428448 = 0;
        return;
    default:
        return;
    }
    if (D_00427C58 != 0) {
        if (func_0031F950(D_004283EC, 0, D_00422EA0, D_00428410, 0xD6C0) != 0) {
            set_task_callback(task, func_00291D70);
            D_00428448 = 0;
        } else {
            set_task_callback(task, func_00291E70);
        }
        return;
    }
    D_00428400 = 0;
    func_0028DFB0(17);
    if (func_0031F500(D_004283EC, 0, D_00423010, D_0055EA80, 6) == 0) {
        set_task_callback(task, func_00290B20);
        return;
    }
    if (func_0031F500(D_004283EC, 0, D_00422F90, D_0055EA80, 6) == 0) {
        set_task_callback(task, func_00290DC0);
        return;
    }
    if (func_0031F500(D_004283EC, 0, D_00422F90, D_0055EA80, 6) == 0)
        set_task_callback(task, func_00290C60);
}
