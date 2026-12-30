#include "m2c_prelude.h"

extern void func_0026A1B0(void *);
extern void func_0026A7A0(void *);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void cleanup_audio_routes(s32);
extern s32 dispatch_registered_resource_format(u8 *);
extern void release_file_request(void *, s32);
extern void relocate_resource_graph(void *);
extern void request_audio_resource_on_route(s32, s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern u8 *D_00428384;
extern f32 D_004960CC[];
typedef void (*Callback)(u8 *);
extern void func_0026AE20(u8 *);

void func_0026AF00(u8 *task)
{
    u8 *requests;
    u8 *slot;
    u8 *data;
    s32 countdown;
    requests = D_00428384;
    slot = task + 0x30;
    data = *((u8 **)(task + 0x30));
    countdown = *((s32 *)(task + 0x34));
    if (countdown != 0) {
        if (countdown == 9) {
            cleanup_audio_routes(-1);
        }
        *((s32 *)(slot + 4)) = *((s32 *)(slot + 4)) - 1u;
        return;
    }
    if (*((s16 *)(*((u8 **)(requests + 0xC)) + 4)) != 3)
        return;
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    set_audio_route_gain(0, D_004960CC[0]);
    request_audio_resource_on_route(0, 0x210AB, 0);
    set_audio_route_state(0, 0);
    *((void **)data) = *((void **)(*((u8 **)requests) + 0x54));
    *((void **)(*((u8 **)requests) + 0x54)) = 0;
    release_file_request(*((void **)requests), 0);
    *((void **)requests) = 0;
    *((void **)(data + 4)) = *((void **)(*((u8 **)(requests + 4)) + 0x54));
    *((void **)(*((u8 **)(requests + 4)) + 0x54)) = 0;
    release_file_request(*((void **)(requests + 4)), 0);
    *((void **)(requests + 4)) = 0;
    *((void **)(data + 8)) = *((void **)(*((u8 **)(requests + 8)) + 0x54));
    *((void **)(*((u8 **)(requests + 8)) + 0x54)) = 0;
    release_file_request(*((void **)(requests + 8)), 0);
    *((void **)(requests + 8)) = 0;
    *((void **)(data + 0xC)) = *((void **)(*((u8 **)(requests + 0xC)) + 0x54));
    *((void **)(*((u8 **)(requests + 0xC)) + 0x54)) = 0;
    release_file_request(*((void **)(requests + 0xC)), 0);
    *((void **)(requests + 0xC)) = 0;
    relocate_resource_graph(*((void **)data));
    dispatch_registered_resource_format(*((u8 **)(data + 4)));
    dispatch_registered_resource_format(*((u8 **)(data + 8)));
    dispatch_registered_resource_format(*((u8 **)(data + 0xC)));
    func_0026A7A0(data);
    func_0026A1B0(data);
    *((s16 *)(data + 0x94)) = 2;
    *((f32 *)(data + 0xA0)) = 35.0f;
    *((Callback *)(task + 0x1C)) = (func_0026AE20 == 0) ? (0) : (func_0026AE20);
}
