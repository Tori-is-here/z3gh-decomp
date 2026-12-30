#include "m2c_prelude.h"
#include "task_callback.h"
M2C_UNK func_002852D0();
s32 func_0031C630();
s32 acquire_render_record_node(s32, float);
M2C_UNK begin_fade_decrement_with_callbacks();
s32 build_render_node_from_source(s32, float);
M2C_UNK dispatch_registered_resource_format();
s32 register_tcb(void *, s32, s32, s32, s32, void *);
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK set_resource_translation_context();
extern M2C_UNK func_00284990[];
extern M2C_UNK func_002849A0[];
extern M2C_UNK D_00422CD0[];
extern M2C_UNK D_00422CE0[];
extern s32 D_00427EB8, D_004282F8, D_004282FC, D_00428300;
extern u8 *D_004283B8;
extern void func_00285040();

void func_002854C0(u8 *arg0)
{
    u8 *state;
    u8 *render;
    s32 resource;
    s16 status;
    state = D_004283B8;
    render = *((u8 **)(arg0 + 0x38));
    status = *((s16 *)(*((u8 **)(state + 4)) + 4));
    if (status != 3) {
        return;
    }
    if (func_0031C630() != 1) {
        return;
    }
    *((s32 *)(state + 8)) = *((s32 *)(*((u8 **)state) + 0x54));
    *((s32 *)(*((u8 **)state) + 0x54)) = 0;
    release_file_request(*((u8 **)state), 0);
    *((u8 **)state) = 0;
    *((s32 *)(state + 0xC)) = *((s32 *)(*((u8 **)(state + 4)) + 0x54));
    *((s32 *)(*((u8 **)(state + 4)) + 0x54)) = 0;
    release_file_request(*((u8 **)(state + 4)), 0);
    *((u8 **)(state + 4)) = 0;
    relocate_resource_graph(*((s32 *)(state + 8)));
    dispatch_registered_resource_format(*((s32 *)(state + 0xC)));
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    *((s32 *)(state + 0x10)) = register_tcb(func_002849A0, 0, 0x1001, 8, 2, D_00422CD0);
    *((s32 *)(state + 0x18)) = register_tcb(func_00284990, 0, 0x3000, 8, 2, D_00422CE0);
    state = D_004283B8;
    resource = *((s32 *)(state + 0xC));
    D_004282F8 = resource;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x2000);
    D_00427EB8 = 0;
    *((s32 *)(render + 0xC)) = acquire_render_record_node(*(*((s32 **)(*((u8 **)(state + 8)) + 0x1C))), 0.0f);
    *((s32 *)(render + 0x10)) =
        build_render_node_from_source(*(*((s32 **)(*((u8 **)(state + 8)) + 0x14))), 0.0f);
    func_002852D0(arg0);
    *(((M2C_UNK **)arg0) + 7) = checked_callback(func_00285040);
}
