#include "m2c_prelude.h"
M2C_UNK func_002580A0();
M2C_UNK func_00258180();
u8 *func_0025E760();
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK retire_tcb_record();
void set_render_record_value(u8 *, s32, f32);
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_animation_node();
extern u8 *D_00427A04;
extern s32 D_00427EB8, D_004282F8, D_004282FC, D_00428300;
extern f32 D_00428304;
extern s32 D_00428320;
extern s32 D_00541C20[];
extern u8 *D_00541C94[];
typedef struct Result { u8 *ptr; s32 pad; s16 index; s16 pad2; } Result;
void func_0023BC00(u8 *arg0)
{
    Result result;
    f32 f;
    f32 limit;
    f32 other;
    f32 *value;
    u8 *base;
    u8 *p;
    u8 *q;
    u8 *data;
    s32 *slot;
    s32 index;
    s32 context;
    s32 first;
    f32 *value2;
    base = D_00427A04;
    f = *((f32 *)arg0) + D_00428304;
    *((f32 *)arg0) = f;
    if (!(f < 85.0f)) {
        index = *((s32 *)(arg0 + 0xC));
        if (D_00428320 != 0) {
            slot = (s32 *)(((u8 *)D_00541C20) + index * 4);
            if (*slot != 0) {
                retire_tcb_record(*slot);
                *slot = 0;
            }
        }
        return;
    }
    if (*((s32 *)(arg0 + 8)) == 1 && D_00541C94[0] != 0) {
        p = D_00541C94[0] + 0x30;
        if (!(f < 8.0f)) {
            if (*((f32 *)p) < 8.0f) {
                *((f32 *)arg0) = 8.0f;
            } else {
                *((f32 *)arg0) = 8.0f;
                *((f32 *)p) = 8.0f;
                *((s32 *)(arg0 + 8)) = 0;
            }
        } else {
            if (!(*((f32 *)p) < 8.0f)) {
                *((f32 *)p) = 8.0f;
            }
        }
    }
    if (((s32)(*((u8 **)(arg0 + 0x10)))) != 0) {
        context = *((s32 *)(base + 0x1110));
        D_004282F8 = context;
        D_00428300 = 0x04010000;
        D_004282FC = 0;
        set_resource_translation_context(context, 0x04010000);
        D_00427EB8 = 0;
        push_render_state_record(0);
        load_default_render_state_record(0);
        set_render_record_value(*((u8 **)(arg0 + 0x10)), 1, *((f32 *)arg0));
        update_render_animation_node(*((u8 **)(arg0 + 0x10)));
        pop_render_state_record();
        func_002580A0(*((s32 *)(arg0 + 0x28)), *((s32 *)(*((u8 **)(arg0 + 0x10)) + 0x30)) + 0x40);
    }
    func_00258180(((s32 *)(base + 0x114C))[*((s32 *)(arg0 + 0x20))], *((s32 *)(arg0 + 0x24)), &result);
    data = result.ptr;
    first = *((s32 *)(data + 0x18));
    index = *((s32 *)(data + 0x14));
    p = (u8 *)(index + ((u32)data));
    index = result.index;
    limit = *((s16 *)(data + *((s32 *)(p + (index - first) * 4)) + 0x10));
    q = *((u8 **)(func_0025E760(*((u8 **)(arg0 + 0x10)), 0x84) + 0x30));
    value = (f32 *)(q + 0x38);
    if (!(*value <= limit)) {
        *value = limit;
    }
    p = func_0025E760(*((u8 **)(arg0 + 0x10)), 0x85);
    other = 36.0f + limit;
    q = *((u8 **)(p + 0x30));
    value2 = (f32 *)(q + 0x20);
    if (!(*value2 <= other)) {
        *value2 = other;
    }
}
