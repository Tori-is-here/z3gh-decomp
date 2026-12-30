#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct { s32 v[4]; } Block16;
s32 func_00230260(s32);
void func_002952A0(void *, void *, void *, void *, Block16 *, s32, s32, s32);
void func_00145200(s32, s32, f32);
void func_00145040(s32, s32, s32, s32);
void func_002BD7D0(u64, u8);
extern Block16 D_old_00455DF0;
extern u8 *g_mode_reset_word_004284DC;
extern u16 D_0058664E[];
extern s8 D_0046A5D6[];
extern f32 D_004960D0[];
extern void func_002C3F00();

void func_002C3F90(u8 *arg0)
{
    s16 local[8] = {28, 22, -32745, -1, 255, 0, 0, 0};
    u16 flags;
    if (func_00230260(*((s32 *)(g_mode_reset_word_004284DC + 0x1C0))) != 0xFF) {
        return;
    }
    flags = D_0058664E[*D_0046A5D6 * 0x5C];
    if (((s32)(flags & 1)) != 0) {
        func_002BD7D0(((u64)0x100000) << 32, 1 << *D_0046A5D6 & 0xFF);
        return;
    }
    if (!(flags & 0x5000)) {
        return;
    }
    func_002952A0(g_mode_reset_word_004284DC + 0x38, g_mode_reset_word_004284DC + 0x14C, g_mode_reset_word_004284DC + 0x158, g_mode_reset_word_004284DC + 0x168,
                 (Block16 *)local, *((s32 *)(g_mode_reset_word_004284DC + 0x274)), *((s32 *)(g_mode_reset_word_004284DC + 0x278)), 0x600000);
    func_00145200(0, 0, *D_004960D0);
    if (!(*D_004960D0 <= 0.0f)) {
        func_00145040(0, 0, 5, 0);
    }
    set_task_callback(arg0, func_002C3F00);
}
