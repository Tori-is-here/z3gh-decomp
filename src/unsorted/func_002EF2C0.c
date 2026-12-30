#include "m2c_prelude.h"

M2C_UNK func_00294360();
M2C_UNK func_002EE750();
M2C_UNK func_002F04F0();
M2C_UNK append_render_queue_record();
M2C_UNK cleanup_audio_routes();
M2C_UNK dispatch_secondary_scene_runtime_mode();
M2C_UNK enqueue_render_graph_record();
M2C_UNK prepare_then_dispatch_scene_runtime_mode();
extern f32 D_0042803C;
extern s16 D_00578828[];
extern s16 D_0057E7F4[];

extern s8 D_00578811[];
void func_002EF2C0(u8 *arg0)
{
    s8 *new_var;
    f32 temp_f2;
    u8 *temp_a0;
    u8 *temp_s0;
    temp_s0 = *((u8 **)(arg0 + 0x30));
    temp_f2 = *((f32 *)(temp_s0 + 0x120)) - D_0042803C;
    *((f32 *)(temp_s0 + 0x120)) = temp_f2;
    if (!(temp_f2 < 0.0f)) {
        new_var = temp_s0;
        *((f32 *)(new_var + 0x2C)) = 1.0f - temp_f2 / 60.0f;
        func_002EE750(temp_s0);
        *((f32 *)(*((u8 **)(temp_s0 + 0x28)) + 0x5C)) = *((f32 *)(temp_s0 + 0x2C));
        append_render_queue_record(*((u8 **)(temp_s0 + 0x28)));
        return;
    }
    cleanup_audio_routes(1);
    new_var = temp_s0;
    temp_a0 = *((u8 **)(new_var + 0x28));
    if (temp_a0 != 0) {
        enqueue_render_graph_record(temp_a0, 0);
        *((u8 **)(new_var + 0x28)) = 0;
    }
    *D_0057E7F4 = -1;
    if (*((u16 *)(new_var + 0xe4)) & 0x80) {
        func_00294360();
    }
    D_00578811[0] = 0;
    *D_00578828 = 1;
    func_002F04F0(arg0);
    dispatch_secondary_scene_runtime_mode();
    prepare_then_dispatch_scene_runtime_mode();
}
