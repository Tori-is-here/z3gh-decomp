#include "m2c_prelude.h"
#include "task_callback.h"
extern s32 g_card_status, g_card_result, D_004283EC;
extern void *D_00428420;
extern u8 D_0055EA80[], D_0040C630[];
extern char D_00422F90[], D_00422FB0[], D_00422FC8[], D_00422FE0[];
extern void *func_0028E230(void *, s32, void *);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void release_pool_block(void *);
extern s32 func_0031F720(s32, s32, const char *, void *, void *, s32);
extern s32 func_0031F500(s32, s32, const char *, void *, s32);
extern void func_002909F0(), func_00290DC0(), func_00290C60();
void func_00290B20(u8 *task)
{
    switch (g_card_status) {
    case 2:
    case 3:
        break;
    default:
        return;
    }
    if (func_0028E230(D_0055EA80, g_card_result, D_0040C630) != 0) {
        D_00428420 = allocate_pool_block(0xD6C0, 0, D_00422FC8, 0xAC4);
        if (func_0031F720(D_004283EC, 0, D_00422FE0, D_00428420, 0, 0xD680) == 0) {
            set_task_callback(task, func_002909F0);
            return;
        }
        release_pool_block(D_00428420);
        D_00428420 = 0;
    }
    if (func_0031F500(D_004283EC, 0, D_00422F90, D_0055EA80, 6) == 0) {
        set_task_callback(task, func_00290DC0);
        return;
    }
    if (func_0031F500(D_004283EC, 0, D_00422FB0, D_0055EA80, 6) == 0)
        set_task_callback(task, func_00290C60);
}
