#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct { u64 a, b; } Q16;
s32 func_00230260(s32);
void func_002952A0(void *, void *, void *, void *, Q16 *, s32, s32, s32);
extern Q16 D_old_00454110;
extern u8 *g_mode_reset_word_0042846C;
extern void func_002A2E90();

void func_002A3130(void *arg0)
{
    s16 sp20[8] = {3, 1, 4, -1, 255, 0, 0, 0};
    if (func_00230260(*((s32 *)(g_mode_reset_word_0042846C + 0x6C))) == 0xFF) {
        func_002952A0(g_mode_reset_word_0042846C + 0x10, g_mode_reset_word_0042846C + 0x64, g_mode_reset_word_0042846C + 0x68, g_mode_reset_word_0042846C + 0x6C, (Q16 *)sp20,
                     0x8000, 0x10000, 0x200000);
        set_task_callback(arg0, func_002A2E90);
    }
}
