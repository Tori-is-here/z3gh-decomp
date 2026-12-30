#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_0026BF70();
M2C_UNK func_002C8490();
M2C_UNK begin_fade_decrement_with_callbacks();
M2C_UNK dispatch_registered_resource_format();
M2C_UNK func_001A7790();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK request_audio_resource_on_route();
M2C_UNK sample_render_track_c_from_segment_chain(s32, void *, s32, float);
M2C_UNK set_audio_route_gain(s32, float);
M2C_UNK set_audio_route_state();
M2C_UNK set_render_runtime_word_00231E00();
extern u8 *g_mode_reset_word_00428388;
extern s16 D_004960B4[];
extern f32 D_004960CC[];
extern void func_0026CC10();

void func_0026CDF0(u8 *arg0)
{
    s32 sp40[8];
    u8 *state = *((u8 **)(arg0 + 0x30));
    u8 *work = g_mode_reset_word_00428388;
    if (*((s16 *)(*((u8 **)(work + 4)) + 4)) == 3) {
        *((s32 *)(work + 0xC)) = *((s32 *)(*((u8 **)(work + 0)) + 0x54));
        *((s32 *)(*((u8 **)(work + 0)) + 0x54)) = 0;
        release_file_request(*((u8 **)(work + 0)), 0);
        *((u8 **)(work + 0)) = 0;
        *((s32 *)(work + 0x10)) = *((s32 *)(*((u8 **)(work + 4)) + 0x54));
        *((s32 *)(*((u8 **)(work + 4)) + 0x54)) = 0;
        release_file_request(*((u8 **)(work + 4)), 0);
        *((u8 **)(work + 4)) = 0;
        relocate_resource_graph(*((s32 *)(work + 0xC)));
        dispatch_registered_resource_format(*((s32 *)(work + 0x10)));
        *((s32 *)(work + 0x14)) = *((s32 *)(*((u8 **)(work + 8)) + 0x54));
        *((s32 *)(*((u8 **)(work + 8)) + 0x54)) = 0;
        release_file_request(*((u8 **)(work + 8)), 0);
        *((u8 **)(work + 8)) = 0;
        func_001A7790(*((s32 *)(work + 0x14)));
        begin_fade_decrement_with_callbacks(-1, 0, 0);
        work = g_mode_reset_word_00428388;
        if (*D_004960B4 != 0) {
            set_render_runtime_word_00231E00(1);
        } else {
            set_render_runtime_word_00231E00(0);
        }
        sample_render_track_c_from_segment_chain(*((s32 *)(*((u8 **)(*((u8 **)(work + 0xC)) + 0x1C)) + 0x74)),
                                                 sp40, -1, 0.0f);
        func_002C8490(*((s32 *)(state + 0x58)), sp40);
        *((s32 *)(state + 0)) = 0;
        func_0026BF70(state);
        *((s8 *)(state + 0x65)) = 1;
        *((f32 *)(state + 0x5C)) = 40.0f;
        set_audio_route_gain(0, *D_004960CC);
        request_audio_resource_on_route(0, 0x210AD, 0);
        set_audio_route_state(0, 0);
        set_task_callback((void *)arg0, func_0026CC10);
    }
}
