#include "m2c_prelude.h"
#include "task_callback.h"

extern s32 g_card_status, g_card_transferred, D_004283EC, D_00428400;
extern u8 *D_00428410, *D_00428420;
extern u8 D_0055EA80[];
extern char D_00422F90[], D_00422FB0[];
extern s32 func_001F2300(void *, s32);
extern void func_001F2510(void *);
extern void func_00290630(void *, void *);
extern void release_pool_block(void *);
extern s32 func_0031F500(s32, s32, const char *, void *, s32);
extern void func_00290C60(), func_00290DC0();

void func_002909F0(u8 *task)
{
    switch (g_card_status) {
    case 2:
        if (g_card_transferred == 0xD680) {
            if (func_001F2300(D_00428420, 0xD680) == 0) {
                D_00428400 |= 8;
                func_001F2300(D_00428410, 0xD6C0);
                func_00290630(D_00428410, D_00428420);
                func_001F2510(D_00428410);
            }
            release_pool_block(D_00428420);
            D_00428420 = 0;
        }
        /* fall through */
    case 3:
        if (func_0031F500(D_004283EC, 0, D_00422F90, D_0055EA80, 6) != 0) {
            if (func_0031F500(D_004283EC, 0, D_00422FB0, D_0055EA80, 6) == 0)
                set_task_callback(task, func_00290C60);
            return;
        }
        break;
    default:
        return;
    }
    set_task_callback(task, func_00290DC0);
}
