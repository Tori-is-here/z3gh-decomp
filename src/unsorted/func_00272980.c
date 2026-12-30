#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct { s32 count; s32 values[7]; } RenderList;
void func_00282A60(void *, f32, f32);
s32 func_002BC250(s32);
void func_002BC280(s32, RenderList *);
void build_and_dispatch_render_records_from_source_graph(s32, s32, f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void queue_zbuf_register_update(s32,s32);
void set_resource_translation_context(s32,s32);
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8, D_004282FC, D_00428300;
extern u8 *D_00428394;
extern u8 D_00543C90[];
extern void func_00272B40(u8 *);

void func_00272980(u8 *arg0)
{
    RenderList list;
    s32 *state;
    u8 **slot;
    s16 *dst;
    s32 *src;
    s32 i;
    s32 context;
    context = *((s32 *)(D_00428394 + 0x1C));
    D_004282F8 = context;
    D_00428300 = 0x11401100;
    D_004282FC = 0;
    set_resource_translation_context(context, 0x11401100);
    D_00427EB8 = 0;
    queue_zbuf_register_update(0, 1);
    push_render_state_record(0);
    load_default_render_state_record(0);
    state = (s32 *)(D_00428394 + 0x28);
    build_and_dispatch_render_records_from_source_graph(
        (*((s32 **)(*((u8 **)(D_00428394 + 0x18)) + 0x14)))[state[0]], 1, state[2] * D_0042803C);
    state[2]++;
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
    slot = (u8 **)(*((u8 **)(D_00428394 + 0x14)) + 0x30);
    if (func_002BC250(0) == 4) {
        func_002BC280(0, &list);
        dst =
            (s16 *)(D_00543C90 + *((s32 *)(D_00428394 + 0x20)) * 0xD6C0 + *((s8 *)(*slot + 4)) * 14 + 0x8e2);
        i = 0;
        if (i < list.count) {
            s16 *out;
            src = (s32 *)(&list);
            out = dst;
            do {
                s32 value = src[1];
                i++;
                *out = value;
                src++;
                out++;
            } while (i < list.count);
        }
        if (i < 7) {
            s16 *out = dst + i;
            do {
                i++;
                *out = -1;
                out++;
            } while (i < 7);
        }
        (*slot)[0xB] = 3;
        func_00282A60(*((void **)(D_00428394 + 0x14)), 1.0f, 1.0f);
        set_task_callback(arg0, func_00272B40);
        return;
    }
}
