#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_002FADE0();
M2C_UNK func_002FB070();
s32 build_render_node_from_source(s32, float);
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_0042854C;
extern void func_002FCAF0();

void func_002FCCA0(u8 *arg0)
{
    s32 temp_a0;
    s8 *temp_s0;
    u8 *temp_s0_2;
    s8 *new_var;
    u8 *temp_s1;
    temp_s0 = D_0042854C;
    temp_s1 = *((u8 **)(arg0 + 0x30));
    if (((void *)(*((s32 *)(temp_s0 + 0x14)))) == 0) {
        if (*((s16 *)(*((u8 **)(temp_s0 + 8)) + 4)) != 3) {
            return;
        }
        *((s32 *)(temp_s0 + 0xC)) = *((s32 *)(*((u8 **)temp_s0) + 0x54));
        *((s32 *)(*((u8 **)temp_s0) + 0x54)) = 0;
        release_file_request(*((u8 **)temp_s0), 0);
        *((s32 *)temp_s0) = 0;
        new_var = temp_s0;
        *((s32 *)(new_var + 0x10)) = *((s32 *)(*((u8 **)(new_var + 4)) + 0x54));
        *((s32 *)(*((u8 **)(new_var + 4)) + 0x54)) = 0;
        release_file_request(*((u8 **)(new_var + 4)), 0);
        *((u8 **)(new_var + 4)) = 0;
        *((s32 *)(new_var + 0x14)) = *((s32 *)(*((u8 **)(new_var + 8)) + 0x54));
        *((s32 *)(*((u8 **)(new_var + 8)) + 0x54)) = 0;
        release_file_request(*((u8 **)(new_var + 8)), 0);
        *((u8 **)(new_var + 8)) = 0;
        relocate_resource_graph(*((s32 *)(new_var + 0xC)));
        dispatch_registered_resource_format(*((s32 *)(new_var + 0x10)));
        dispatch_registered_resource_format(*((s32 *)(new_var + 0x14)));
        goto block_3;
    } else {
    block_3:
        temp_s0_2 = D_0042854C;

        temp_a0 = *((s32 *)(temp_s0_2 + 0x10));
        D_004282F8 = temp_a0;
        D_00428300 = 0x5000;
        D_004282FC = 0;
        set_resource_translation_context(temp_a0, 0x5000);
        D_00427EB8 = 0;
        *((s32 *)temp_s1) =
            build_render_node_from_source(*(*((s32 **)(*((u8 **)(temp_s0_2 + 0xC)) + 0x14))), 0.0f);
        *(temp_s1 + 0x174) = 1;
        *((s32 *)(temp_s1 + 0x11C)) = 0x41F00000;
        *((s16 *)(temp_s1 + 0x128)) = 0x21;
        func_002FB070(temp_s1);
        func_002FADE0(temp_s1);
        set_task_callback(arg0, func_002FCAF0);
    }
}
