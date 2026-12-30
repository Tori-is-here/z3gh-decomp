#include "m2c_prelude.h"

#include "selection_menu_task.h"
#include "task_callback.h"
void func_002C8490(s32, void *);
void func_002C84A0(s32, s32);
s32 request_audio_resource_on_route(s32, s32, s32);
void sample_render_track_c_from_segment_chain(s32, void *, s32, f32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern f32 D_004960D4[];

typedef struct { f32 v[8]; } Vec4;

void func_00269580(u8 *arg0)
{
    Vec4 sp30;
    u8 *s1 = *((u8 **)(arg0 + 0x34));
    func_00268E50((SelectionMenuState *)s1);
    if ((*((f32 *)(s1 + 0x4C)) -= 1.0f) <= 0.0f) {
        sample_render_track_c_from_segment_chain(*((s32 *)(*((u8 **)(*((u8 **)s1) + 0x1C)) + 0x1B4)), &sp30,
                                                 -1, 0.0f);
        func_002C8490(*((s32 *)(s1 + 0x64)), &sp30);
        func_002C84A0(*((s32 *)(s1 + 0x64)), 0);
        *((s32 *)(s1 + 0x40)) = 0;
        *((s32 *)(s1 + 0x3c)) = 0;
        *((s32 *)(s1 + 0x68)) = request_audio_resource_on_route(1, 0x210F1, 0);
        set_audio_route_gain(*((s32 *)(s1 + 0x68)), D_004960D4[0]);
        set_audio_route_state(*((s32 *)(s1 + 0x68)), 1);
        *(s1 + 0x6C) = 0;
        set_task_callback(arg0, func_002691B0);
    }
}
