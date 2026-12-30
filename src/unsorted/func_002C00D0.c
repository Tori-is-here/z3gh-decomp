#include "m2c_prelude.h"

M2C_UNK func_002BF010();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *g_mode_reset_word_004284D8;

void func_002C00D0(void *arg0) {
    s32 temp_a0;
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x30);
    temp_a0 = M2C_FIELD(g_mode_reset_word_004284D8, s32 *, 0x10);
    D_004282F8 = temp_a0;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x1000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    func_002BF010(temp_s0);
    flush_render_queue_records();
}
