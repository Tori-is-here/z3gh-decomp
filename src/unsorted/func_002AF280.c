#include "m2c_prelude.h"
#include "task_callback.h"

f32 func_002B7BA0();
s32 acquire_render_record_node(s32, f32);
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph(u8 *);
M2C_UNK set_render_record_value(s32, s32, f32);
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00428480;
extern void func_002AEFC0();

void func_002AF280(u8 *arg0)
{
    s32 temp_a0;
    s8 *new_var;
    u8 *temp_a1;
    new_var = D_00428480;
    if (*((f32 *)(new_var + 0x98)) == 0.0f) {
        *((f32 *)(new_var + 0x98)) = *((f32 *)(new_var + 0x98)) + func_002B7BA0();
        return;
    }
    temp_a1 = *((u8 **)(new_var + 0x6C));
    if (*((s16 *)(*((u8 **)(new_var + 0x6C)) + 4)) != 3 || *((s16 *)(*((u8 **)(new_var + 0x70)) + 4)) != 3) {
        if (arg0 != NULL) {
        }
        return;
    }
    *((u8 **)(new_var + 0x74)) = *((u8 **)(temp_a1 + 0x54));
    *((s32 *)(new_var + 0x78)) = *((s32 *)(*((u8 **)(new_var + 0x70)) + 0x54));
    relocate_resource_graph(*((u8 **)(new_var + 0x74)));
    *((u8 **)(*((u8 **)(new_var + 0x6C)) + 0x54)) = 0;
    *((s32 *)(*((u8 **)(new_var + 0x70)) + 0x54)) = 0;
    release_file_request(*((u8 **)(new_var + 0x6C)), 0);
    release_file_request(*((u8 **)(new_var + 0x70)), 0);
    *((u8 **)(new_var + 0x6C)) = 0;
    *((u8 **)(new_var + 0x70)) = 0;
    temp_a0 = *((s32 *)(new_var + 0x78));
    D_004282F8 = temp_a0;
    D_00428300 = 0x870000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x870000);
    D_00427EB8 = 0;
    *((s32 *)(new_var + 0x88)) =
        acquire_render_record_node(*((s32 *)(*((u8 **)(*((u8 **)(new_var + 0x74)) + 0x1C)) + 0x30)), 0.0f);
    *((s32 *)(new_var + 0x8C)) =
        acquire_render_record_node(*((s32 *)(*((u8 **)(*((u8 **)(new_var + 0x74)) + 0x1C)) + 0x34)), 0.0f);
    *((s32 *)(new_var + 0x7C)) = 0;
    *((f32 *)(new_var + 0x98)) = 0.0f;
    set_render_record_value(*((s32 *)(new_var + 0x88)), 1, 0.0f);
    set_render_record_value(*((s32 *)(new_var + 0x8C)), 1, 0.0f);
    set_task_callback(arg0, func_002AEFC0);
}
