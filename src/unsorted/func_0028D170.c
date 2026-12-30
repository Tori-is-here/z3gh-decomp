#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct tcb_record tcb_record;
typedef void (*StageMenuTick)(tcb_record *);

void func_001327B0(void *, s32, float, float);
M2C_UNK func_0028A270();
M2C_UNK func_0028C080();
void configure_view_projection_state(void *, float, float);
M2C_UNK dispatch_registered_resource_format();
M2C_UNK fill_default_view_projection_parameters();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK transform_four_vectors_with_two_global_matrices();
extern M2C_UNK g_mode_vu_render_state_context_003A7000[];
extern u8 *D_004283CC;
extern void func_0028CFD0(tcb_record *);
typedef struct { s16 v; u8 pad[10]; } Ent12;

void func_0028D170(tcb_record *record)
{
    u8 sp40[0x60];
    u8 temp_a1;
    s8 *new_var2;
    u8 *temp_s0;
    u8 *temp_s1;
    s8 *new_var3;
    temp_s0 = D_004283CC;
    temp_s1 = *((u8 **)(((u8 *)record) + 0x30));
    if (*((s16 *)(*((u8 **)(temp_s0 + 4)) + 4)) == 3) {
        *((s32 *)(temp_s1 + 8)) = *((s32 *)(*((u8 **)(temp_s0 + 8)) + 0x54));
        new_var3 = (s8 *)temp_s0;
        *((s32 *)(*((u8 **)(new_var3 + 8)) + 0x54)) = 0;
        release_file_request(*((u8 **)(new_var3 + 8)), 0);
        *((s32 *)(new_var3 + 8)) = 0;
        *((s32 *)(temp_s1 + 0xC)) = *((s32 *)(*((u8 **)(new_var3 + 0xC)) + 0x54));
        *((s32 *)(*((u8 **)(new_var3 + 0xC)) + 0x54)) = 0;
        release_file_request(*((u8 **)(new_var3 + 0xC)), 0);
        *((u8 **)(new_var3 + 0xC)) = 0;
        *((s32 *)(temp_s1 + 0x10)) = *((s32 *)(*((u8 **)(new_var3 + 0x10)) + 0x54));
        *((s32 *)(*((u8 **)(new_var3 + 0x10)) + 0x54)) = 0;
        release_file_request(*((u8 **)(new_var3 + 0x10)), 0);
        *((u8 **)(new_var3 + 0x10)) = 0;
        *((s32 *)temp_s1) = *((s32 *)(*((u8 **)new_var3) + 0x54));
        *((s32 *)(*((u8 **)new_var3) + 0x54)) = 0;
        release_file_request(*((u8 **)new_var3), 0);
        *((u8 **)new_var3) = 0;
        new_var2 = (s8 *)temp_s1;
        *((s32 *)(new_var2 + 4)) = *((s32 *)(*((u8 **)(new_var3 + 4)) + 0x54));
        *((s32 *)(*((u8 **)(new_var3 + 4)) + 0x54)) = 0;
        release_file_request(*((u8 **)(new_var3 + 4)), 0);
        *((u8 **)(new_var3 + 4)) = 0;
        dispatch_registered_resource_format(*((s32 *)(new_var2 + 8)));
        dispatch_registered_resource_format(*((s32 *)(new_var2 + 0xC)));
        dispatch_registered_resource_format(*((s32 *)(new_var2 + 0x10)));
        relocate_resource_graph(*((s32 *)new_var2));
        dispatch_registered_resource_format(*((s32 *)(new_var2 + 4)));
        func_0028A270(temp_s1);
        func_0028C080(temp_s1);
        temp_a1 = *(new_var2 + 0x260);
        *((s16 *)(new_var2 + 0x25C)) = ((Ent12 *)(temp_s1 + 0x4C))[temp_a1].v;
        *((s32 *)(temp_s1 + 0x28C)) = 0x42700000;
        push_vu_register_state(g_mode_vu_render_state_context_003A7000, temp_a1);
        fill_default_view_projection_parameters(sp40);
        func_001327B0(sp40, 0, 0.0f, 0.0f);
        configure_view_projection_state(sp40, 0.0f, 0.0f);
        transform_four_vectors_with_two_global_matrices(0);
        pop_vu_register_states(1);
        set_task_callback(record, func_0028CFD0);
    }
}
