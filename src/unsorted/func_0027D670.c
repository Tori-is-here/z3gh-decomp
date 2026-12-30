#include "m2c_prelude.h"
#include "task_callback.h"

s32 func_00271500();
void func_00271520(s32, s32);
void func_00271570(s32);
void func_002943F0(s32,s32,s32,s32,s32,s32,s32,s32,s32);
void request_audio_resource_on_route(s32,s32,s32);
void set_audio_route_gain(s32,f32);
void set_audio_route_state(s32,s32);
extern void func_0027E1C0();
extern void func_0027EB10();
extern s32 D_0040C170[];
extern u8 *D_004283AC;
extern f32 D_004960D4[];

void func_0027D670(u8 *arg0)
{
    int new_var2;
    u8 *state;
    s32 resource;
    u8 *p;
    state = arg0 + 0x30;
    if (((void *)(*((s32 *)(arg0 + 0x34)))) != 0) {
        p = D_004283AC;
        *((s32 *)(p + 0x98)) = 1;
        *((s32 *)(p + 0xA0)) = 0;
        p = D_004283AC;
        *((s32 *)(p + 0xF8)) = 6;
        *((s32 *)(p + 0x100)) = 0;
        p = D_004283AC;
        *((s32 *)(p + 0x128)) = 7;
        *((s32 *)(p + 0x130)) = 0;
        p = D_004283AC;
        *((s32 *)(p + 0xC8)) = 9;
        *((s32 *)(p + 0xD0)) = 0;
        p = D_004283AC;
        *((s32 *)(p + 0xD8)) = -1;
        func_00271520(2, *((s32 *)(p + 0xD8)));
        *((s32 *)state) = 0x3C;
        set_audio_route_state(1, 1);
        func_00271570(0);
        func_002943F0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
        set_task_callback(arg0, func_0027EB10);
    } else {
        new_var2 = 0;
        state = D_004283AC + 0xC8;
        *((s32 *)(state + 0x10)) = (func_00271500() & 0xFF) + new_var2;
        func_00271520(2, *((s32 *)(state + 0x10)));
        resource = D_0040C170[func_00271500() & 0xFF];
        set_audio_route_gain(1, D_004960D4[new_var2]);
        set_audio_route_state(1, new_var2);
        request_audio_resource_on_route(1, resource | 0x20000, new_var2);
        set_task_callback(arg0, func_0027E1C0);
    }
}
