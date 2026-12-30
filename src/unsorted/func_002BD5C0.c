#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_002BCB20();
s32 build_render_node_from_source(s32 arg0, f32 arg1);
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *g_mode_reset_word_004284D4;
extern void func_002BD510();

void func_002BD5C0(void *arg0)
{
    s8 *new_var3;
    s8 *new_var2;
    s32 temp_a0;
    void *temp_s0;
    temp_s0 = *((void **)(((s8 *)arg0) + 0x30));
    new_var2 = g_mode_reset_word_004284D4;
    func_002BCB20();
    if (((void *)(*((s32 *)(new_var2 + 0x18)))) == 0) {
        if (*((s16 *)(((s8 *)(*((void **)(new_var2 + 0x10)))) + 4)) != 3) {
            return;
        }
        *((void **)(new_var2 + 0x14)) = *((void **)(((s8 *)(*((void **)(new_var2 + 0xC)))) + 0x54));
        *((void **)(((s8 *)(*((void **)(new_var2 + 0xC)))) + 0x54)) = 0;
        release_file_request(*((void **)(new_var2 + 0xC)), 0);
        *((void **)(new_var2 + 0xC)) = 0;
        *((s32 *)(new_var2 + 0x18)) = *((s32 *)(((s8 *)(*((void **)(new_var2 + 0x10)))) + 0x54));
        *((s32 *)(((s8 *)(*((void **)(new_var2 + 0x10)))) + 0x54)) = 0;
        release_file_request(*((void **)(new_var2 + 0x10)), 0);
        *((void **)(new_var2 + 0x10)) = 0;
        relocate_resource_graph(*((s32 *)(new_var2 + 0x14)));
        dispatch_registered_resource_format(*((s32 *)(new_var2 + 0x18)));
        goto block_3;
    } else {
    block_3:
        temp_a0 = *((s32 *)(new_var2 + 0x18));

        D_004282F8 = temp_a0;
        D_00428300 = 0xFF00;
        D_004282FC = 0;
        set_resource_translation_context(temp_a0, 0xFF00);
        new_var3 = arg0;
        new_var3 = new_var3 + 0x1C;
        D_00427EB8 = 0;
        *((s32 *)(((s8 *)temp_s0) + 0xC)) = build_render_node_from_source(
            *(*((s32 **)(((s8 *)(*((void **)(new_var2 + 0x14)))) + 0x14))), 0.0f);
        *((s32 *)(new_var2 + 0x28)) = 2;
        *((TaskCallback *)new_var3) = checked_callback(func_002BD510);
    }
}
