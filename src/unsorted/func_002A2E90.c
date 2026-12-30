#include "m2c_prelude.h"
void func_00145200(s32, s32, f32);
M2C_UNK func_00145040();
M2C_UNK func_001F3600();
M2C_UNK func_001F3620();
M2C_UNK func_00294FB0();
M2C_UNK func_00295010();
M2C_UNK func_002952A0();
M2C_UNK collect_render_node_graph();
M2C_UNK retire_tcb_record();
typedef struct { s128 v[3]; } Table;
extern Table D_old_00454120;
extern u8 *g_mode_reset_word_0042846C;
extern u16 D_0058664E[], D_00586706[];
extern s8 D_0046A5CD[], D_0046A5D6[];
extern f32 D_004960D0[];
extern void func_002A2DC0();
void func_002A2E90(u8 *arg0)
{
    s16 table[24] = {4, 2, -32767, -1, 5, 3, 13, 14, 6, 4, 13, 14, 7, 5, 13, 14, 8, 6, 13, 14, 255, 0, 0, 0};
    s32 buttons = *D_0058664E | *D_00586706;
    if (buttons & 0x1000) {
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 5, 0);
        }
        func_001F3620(5, 0);
        func_001F3600(-1, 0);
        *((void **)(arg0 + 0x1c)) = 0;
        return;
    }
    if (buttons & 8) {
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 0, 0);
        }
        if (*D_0058664E & 8) {
            *D_0046A5D6 = 0;
        } else {
            *D_0046A5D6 = 1;
        }
        *D_0046A5CD = 0;
        if (((void *)(*((s32 *)(g_mode_reset_word_0042846C + 0x70)))) != 0) {
            collect_render_node_graph(*((s32 *)(g_mode_reset_word_0042846C + 0x70)), 1);
            *((s32 *)(g_mode_reset_word_0042846C + 0x70)) = 0;
        }
        if (((void *)(*((s32 *)(g_mode_reset_word_0042846C + 0x1c)))) != 0) {
            retire_tcb_record(*((s32 *)(g_mode_reset_word_0042846C + 0x1c)));
            *((s32 *)(g_mode_reset_word_0042846C + 0x1c)) = 0;
        }
        {
            u8 *p = g_mode_reset_word_0042846C;
            *((s16 *)(((u8 *)table) + *((s32 *)(p + 0xb0)) * 8 + 12)) = 11;
            arg0++;
            arg0 -= 1;
            *((s16 *)(((u8 *)table) + *((s32 *)(p + 0xb0)) * 8 + 14)) = 12;
            func_002952A0(p + 0x10, p + 0x64, p + 0x68, p + 0x6c, table, 0x8000, 0x10000, 0x200000);
        }
        func_00295010(*((s32 *)(g_mode_reset_word_0042846C + 0x28)), *((s32 *)(g_mode_reset_word_0042846C + 0x64)), 16, 0);
        func_00294FB0(*((s32 *)(g_mode_reset_word_0042846C + 0x28)), 0, *((s32 *)(g_mode_reset_word_0042846C + 0x64)), 16);
        func_00295010(*((s32 *)(g_mode_reset_word_0042846C + 0x2c)), *((s32 *)(g_mode_reset_word_0042846C + 0x64)), 17, 0);
        func_00294FB0(*((s32 *)(g_mode_reset_word_0042846C + 0x2c)), 0, *((s32 *)(g_mode_reset_word_0042846C + 0x64)), 17);
        func_00295010(*((s32 *)(g_mode_reset_word_0042846C + 0x30)), *((s32 *)(g_mode_reset_word_0042846C + 0x64)), 18, 0);
        func_00294FB0(*((s32 *)(g_mode_reset_word_0042846C + 0x30)), 0, *((s32 *)(g_mode_reset_word_0042846C + 0x64)), 18);
        *((void (**)())(arg0 + 0x1C)) = (func_002A2DC0 == 0) ? (0) : (func_002A2DC0);
    }
}
