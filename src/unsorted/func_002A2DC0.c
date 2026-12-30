#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct { s32 a, b, c, d; } Quad;
s32 func_00230260(s32);
void func_00294FB0(s32, s32, s32, s32);
void func_002952A0(void *, void *, void *, void *, Quad *, s32, s32, s32);
extern Quad D_old_00454150;
extern u8 *g_mode_reset_word_0042846C;
extern void func_002A29E0();

typedef struct { u8 pad[0x1C]; void *f1C; } Obj;
void func_002A2DC0(Obj *arg0)
{
    s16 sp20[8] = {9, 7, -32765, -1, 255, 0, 0, 0};
    if (func_00230260(*((s32 *)(g_mode_reset_word_0042846C + 0x74))) != 0xFF) {
        return;
    }
    func_002952A0(g_mode_reset_word_0042846C + 0x10, g_mode_reset_word_0042846C + 0x64, g_mode_reset_word_0042846C + 0x68, g_mode_reset_word_0042846C + 0x6C, (Quad *)sp20,
                 0x8000, 0x10000, 0x200000);
    func_00294FB0(*((s32 *)(g_mode_reset_word_0042846C + 0x34)), 0, *((s32 *)(g_mode_reset_word_0042846C + 0x64)),
                 *((s32 *)(g_mode_reset_word_0042846C + 0xB0)) + 0xF);
    set_task_callback(arg0, func_002A29E0);
}
