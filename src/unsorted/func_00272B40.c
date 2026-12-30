#include "m2c_prelude.h"
#include "task_callback.h"

typedef union { struct { s32 count; s32 values[7]; } view; s32 words[8]; } RenderList;
typedef struct RenderGraphSourceNode RenderGraphSourceNode;
void func_00282A60(void *, f32, f32);
void func_00282B60(void *);
u32 func_002BC0B0(s32);
void func_002BC350(s32);
void func_002BC210(s32);
void func_002BC0D0(s32, s32, RenderList *);
void func_00271510(s8);
s32 func_00145200(s32, s32, f32);
s32 func_00145040(s32, s32, s32, s32 *);
void build_and_dispatch_render_records_from_source_graph(const RenderGraphSourceNode *, s32, f32);
void load_default_render_state_record(const void *);
void pop_render_state_record(void);
void push_render_state_record(const void *);
void queue_zbuf_register_update(s32,s32);
void set_resource_translation_context(u8 *,s32);
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern u8 *D_004282F8; extern s32 D_004282FC, D_00428300;
extern u8 *D_00428394;
extern u8 D_00543C90[];
extern u16 D_0058664E[], D_00586706[];
extern f32 D_004960D0[];
extern void func_00272980(u8 *);
extern void func_00272830(u8 *);

void func_00272B40(u8 *arg0)
{
    RenderList list;
    s32 *state;
    u8 **slot;
    u8 *menu;
    u8 *saved;
    s16 *src;
    s32 *out;
    s32 i;
    u8 *context;
    context = *((u8 **)(D_00428394 + 0x1C));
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
        (*((const RenderGraphSourceNode ***)(*((u8 **)(D_00428394 + 0x18)) + 0x14)))[state[0]], 1,
        state[2] * D_0042803C);
    state[2]++;
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
    menu = D_00428394;
    slot = (u8 **)(*((u8 **)(menu + 0x14)) + 0x30);
    if ((D_0058664E[0] | D_00586706[0]) & 0x1000) {
        s32 index;
        s32 current;
        func_00145200(0, 0, D_004960D0[0]);
        if (!(D_004960D0[0] <= 0.0f))
            func_00145040(0, 0, 5, 0);
        index = *((s32 *)(D_00428394 + 0x20));
        saved = D_00543C90 + index * 0xD6C0;
        out = (s32 *)(D_00428394 + 0x24);
        current = *out;
        if (current != *((s16 *)(saved + 0x8e0))) {
            *((s16 *)(saved + 0x8e0)) = current;
            func_00271510(1);
        } else if (func_002BC0B0(0) != 0) {
            func_00271510(1);
        }
        func_00282B60(*((void **)(D_00428394 + 0x14)));
        func_002BC350(0);
        menu = D_00428394;
        *((s32 *)(menu + 0x28)) = 1;
        *((s32 *)(menu + 0x30)) = 0;
        set_task_callback(arg0, func_00272830);
        return;
    }
    i = 0;
    out = list.words;
    src = (s16 *)(D_00543C90 + *((s32 *)(menu + 0x20)) * 0xD6C0 + *((s8 *)(*slot + 4)) * 14 + 0x8e2);
    do {
        s32 value = *src;
        if (value == -1)
            break;
        out[1] = value;
        ++i;
        ++src;
        ++out;
    } while (i < 7);
    list.view.count = i;
    for (; i < 7; ++i) {
        out = list.words + i;
        out[1] = -1;
    }

    func_002BC0D0(0, *((s8 *)(*slot + 4)), &list);
    if (*((s8 *)(*slot)) == 5) {
        func_00145200(0, 0, D_004960D0[0]);
        if (!(D_004960D0[0] <= 0.0f))
            func_00145040(0, 0, 3, 0);
        *((s32 *)(D_00428394 + 0x24)) = *((s8 *)(*slot + 4));
        func_002BC210(0);
        func_00282A60(*((void **)(D_00428394 + 0x14)), 0.5f, 1.0f);
        set_task_callback(arg0, func_00272980);
        return;
    }
}
