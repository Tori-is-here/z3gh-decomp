#include "m2c_prelude.h"
#include "task_callback.h"

void func_002BC3E0(s32, void *, s32, s32);
void build_and_dispatch_render_records_from_source_graph(s32, s32, f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void queue_zbuf_register_update(s32, s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00428394;
extern u8 D_00543C90[];
extern void func_00272E60(void);

typedef struct RenderList {
    s32 count;
    s32 values[7];
} RenderList;

void func_00272F50(u8 *arg0)
{
    RenderList list;
    s32 *state;
    s16 *src;
    s32 i;
    s32 *dst;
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
    if (*(*((s8 **)(*((u8 **)(D_00428394 + 0x14)) + 0x30))) > 3) {
        src = (s16 *)(D_00543C90 + *((s32 *)(D_00428394 + 0x20)) * 0xD6C0 + 0x8e2);
        i = 0;
        dst = (s32 *)(&list);
        do {
            s16 value = *src;
            if (value == -1)
                break;
            dst[1] = value;
            i++;
            src++;
            dst++;
        } while (i < 7);
        list.count = i;
        if (i < 7) {
            dst = ((s32 *)(&list)) + i;
            do {
                i++;
                dst[1] = -1;
                dst++;
            } while (i < 7);
        }
        func_002BC3E0(0, &list, 0, 1);
        set_task_callback(arg0, func_00272E60);
    }
}
