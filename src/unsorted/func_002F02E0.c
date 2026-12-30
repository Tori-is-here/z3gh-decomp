#include "m2c_prelude.h"
#include "task_callback.h"
M2C_UNK func_001327B0(void *, s32, f32, f32);
M2C_UNK func_00294360();
M2C_UNK func_002943F0();
M2C_UNK func_002EED70();
M2C_UNK append_render_queue_record();
M2C_UNK configure_view_projection_state(void *, f32, f32);
M2C_UNK dispatch_registered_resource_format();
M2C_UNK func_001A7790();
M2C_UNK fill_default_view_projection_parameters();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
s32 register_tcb();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK transform_four_vectors_with_two_global_matrices();
extern M2C_UNK func_002EF0A0[];
extern M2C_UNK func_002EF0B0[];
extern M2C_UNK D_00426DF0[];
extern M2C_UNK D_00426E10[];
extern M2C_UNK g_mode_vu_render_state_context_003A7000[];
extern u8 *D_00428528;
extern void func_002F0170();
typedef struct { s16 v; u8 pad[10]; } Ent12;
void func_002F02E0(u8 *arg0)
{
    u8 sp50[0x60];
    u8 *temp_s1;
    u8 *temp_s0;
    temp_s0 = *((u8 **)(arg0 + 0x30));
    temp_s1 = D_00428528;
    *((f32 *)(*((u8 **)(temp_s0 + 0x28)) + 0x5C)) = *((f32 *)(temp_s0 + 0x2C));
    append_render_queue_record(*((u8 **)(temp_s0 + 0x28)));
    if (*((s16 *)(*((u8 **)(temp_s1 + 4)) + 4)) == 3) {
        *((s32 *)(temp_s0 + 0)) = *((s32 *)(*((u8 **)(temp_s1 + 0)) + 0x54));
        *((s32 *)(*((u8 **)(temp_s1 + 0)) + 0x54)) = 0;
        release_file_request(*((u8 **)(temp_s1 + 0)), 0);
        *((u8 **)(temp_s1 + 0)) = 0;
        *((s32 *)(temp_s0 + 4)) = *((s32 *)(*((u8 **)(temp_s1 + 4)) + 0x54));
        *((s32 *)(*((u8 **)(temp_s1 + 4)) + 0x54)) = 0;
        release_file_request(*((u8 **)(temp_s1 + 4)), 0);
        *((u8 **)(temp_s1 + 4)) = 0;
        relocate_resource_graph(*((s32 *)(temp_s0 + 0)));
        dispatch_registered_resource_format(*((s32 *)(temp_s0 + 4)));
        *((s32 *)(temp_s0 + 0xCC)) = *((s32 *)(*((u8 **)(temp_s1 + 8)) + 0x54));
        *((s32 *)(*((u8 **)(temp_s1 + 8)) + 0x54)) = 0;
        release_file_request(*((u8 **)(temp_s1 + 8)), 0);
        *((u8 **)(temp_s1 + 8)) = 0;
        func_001A7790(*((s32 *)(temp_s0 + 0xCC)));
        if (*((u16 *)(temp_s0 + 0xE4)) & 0x80) {
            func_00294360();
            func_002943F0(6, 0, 0, 0, 0, 0, 0, 0, (s64)0x1F);
        }
        *((s32 *)(temp_s1 + 0x10)) = register_tcb(func_002EF0B0, 0, 0x1001, 8, 2, D_00426DF0);
        *((s32 *)(temp_s1 + 0x14)) = register_tcb(func_002EF0A0, 0, 0x3000, 8, 2, D_00426E10);
        func_002EED70(temp_s0);
        *((s32 *)(temp_s0 + 0x120)) = 0x42480000;
        *((s16 *)(temp_s0 + 0x104)) = ((Ent12 *)(temp_s0 + 0x38))[*((u8 *)(temp_s0 + 0x106))].v;
        push_vu_register_state(g_mode_vu_render_state_context_003A7000);
        fill_default_view_projection_parameters(sp50);
        func_001327B0(sp50, 0, 0.0f, 0.0f);
        configure_view_projection_state(sp50, 0.0f, 0.0f);
        transform_four_vectors_with_two_global_matrices(0);
        pop_vu_register_states(1);
        set_task_callback((void *)arg0, func_002F0170);
    }
}
