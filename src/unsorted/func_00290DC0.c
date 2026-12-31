#include "m2c_prelude.h"
#include "task_callback.h"

extern s32 g_card_status, g_card_result, D_004283EC, D_00428400, D_00428448;
extern u8 *D_00428410;
extern u8 D_0055EA80[], D_0040C5C0[];
extern char D_00422EA0[], D_00422FB0[];
extern u8 *func_0028E230(void *, s32, void *);
extern s32 func_001F2300(void *, s32);
extern void func_001F2510(void *);
extern void func_00271A40(void *, s32);
extern s32 func_0031F500(s32, s32, const char *, void *, s32);
extern s32 func_0031F950(s32, s32, const char *, void *, s32);
extern void func_00290C60(), func_00291D70(), func_00291E70();

void func_00290DC0(u8 *task)
{
    switch (g_card_status) {
    case 2:
    case 3:
        break;
    default:
        return;
    }
    if (func_0028E230(D_0055EA80, g_card_result, D_0040C5C0) != 0) {
        u8 *count;

        D_00428400 |= 4;
        func_001F2300(D_00428410, 0xD6C0);
        count = &D_00428410[0xD56E];
        if (*count < 9) {
            (*count)++;
            func_00271A40(D_00428410, 0x111);
        }
        func_001F2510(D_00428410);
    }
    if (func_0031F500(D_004283EC, 0, D_00422FB0, D_0055EA80, 6) == 0) {
        set_task_callback(task, func_00290C60);
    } else if (func_0031F950(D_004283EC, 0, D_00422EA0, D_00428410, 0xD6C0)) {
        set_task_callback(task, func_00291D70);
        D_00428448 = 0;
    } else {
        set_task_callback(task, func_00291E70);
    }
}
