#include "m2c_prelude.h"

M2C_UNK func_002BD930();
u8 *allocate_pool_block();
M2C_UNK memset_00125858();
s32 queue_file_read_by_id();
M2C_UNK register_tcb();
M2C_UNK start_scene_runtime_mode_task();
extern M2C_UNK D_00426270[];
extern M2C_UNK D_00426280[];
extern u8 *g_mode_reset_word_004284C8;
extern s32 g_mode_reset_word_004284CC;
extern void func_002BBFF0();

void func_002BC950(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    if (g_mode_reset_word_004284CC++ > 0) {
        return;
    }
    g_mode_reset_word_004284C8 = allocate_pool_block(0x3E0, 0, D_00426270, 0x15A);
    memset_00125858(g_mode_reset_word_004284C8, 0, 0x3E0);
    *((s32 *)(g_mode_reset_word_004284C8 + 0x38)) = arg0;
    *((s32 *)(g_mode_reset_word_004284C8 + 0x28)) = arg2;
    *((s32 *)(g_mode_reset_word_004284C8 + 0x3C)) = arg3;
    *((s32 *)(g_mode_reset_word_004284C8 + 0x40)) = arg4;
    start_scene_runtime_mode_task(arg0 + 0x10, 1, 0x11403000, 0);
    func_002BD930();
    *((s32 *)g_mode_reset_word_004284C8) = queue_file_read_by_id(0x1080F, 0, 0);
    *((s32 *)(g_mode_reset_word_004284C8 + 4)) = queue_file_read_by_id(0x10810, 0, 0);
    register_tcb(&func_002BBFF0, 0, arg0, 0x200, 0x400, D_00426280);
}
