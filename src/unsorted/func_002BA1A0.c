#include "m2c_prelude.h"

M2C_UNK func_002B9590();
M2C_UNK func_002B9990();
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK queue_zbuf_register_update();
s32 update_render_state_token_pair();
extern s32 g_mode_reset_word_004284C8;

void func_002BA1A0(void *arg0)
{
    s32 temp_a1;
    s32 temp_s1;
    void *temp_s0;
    queue_zbuf_register_update(0, 1);
    temp_s1 = update_render_state_token_pair(0, 0x30000);
    temp_a1 = *((s32 *)(((s8 *)arg0) + 0x30));
    temp_s0 = (void *)(g_mode_reset_word_004284C8 + temp_a1 * 0x1CC + 0x44);
    push_render_state_record(0, temp_a1);
    load_default_render_state_record(0);
    func_002B9990(temp_s0);
    *((s32 *)(((s8 *)temp_s0) + 0xE4)) = *((s32 *)(((s8 *)temp_s0) + 0xE4)) + 1;
    *((s32 *)(((s8 *)temp_s0) + 0x144)) = *((s32 *)(((s8 *)temp_s0) + 0x144)) + 1;
    func_002B9590(temp_s0);
    *((s32 *)(((s8 *)temp_s0) + 0x114)) = *((s32 *)(((s8 *)temp_s0) + 0x114)) + 1;
    *((s32 *)(((s8 *)temp_s0) + 0x174)) = *((s32 *)(((s8 *)temp_s0) + 0x174)) + 1;
    *((s32 *)(((s8 *)temp_s0) + 0x1A4)) = *((s32 *)(((s8 *)temp_s0) + 0x1A4)) + 1;
    pop_render_state_record();
    update_render_state_token_pair(0, temp_s1);
    queue_zbuf_register_update(0, 0);
}
