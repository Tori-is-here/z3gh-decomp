#include "m2c_prelude.h"
#include "task_callback.h"

s32 func_00230260(void *);
u8 *acquire_render_record_node(void *, float);
void advance_render_animation_node(void *, float);
void collect_render_queue_records(void *);
void flush_render_queue_records(void);
void load_default_render_state_record(void *);
void pop_render_state_mask(void);
void pop_render_state_record(void);
void push_render_state_mask(s32, s32);
void push_render_state_record(void *);
void set_resource_translation_context(s32, s32);
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern void func_00267AE0(void);

void func_00267BF0(u8 *arg0)
{
    u8 record[0x50];
    u8 *base;
    u8 *first;
    u8 *second;
    s32 context;
    context = *((s32 *)(arg0 + 0x34));
    base = arg0 + 0x30;
    D_004282F8 = context;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(context, 0x1000);
    D_00427EB8 = 0;
    load_default_render_state_record(record);
    *((float *)(record + 8)) = 7000.0f;
    push_render_state_record(record);
    push_render_state_mask(0, -1);
    first = *((u8 **)(base + 8));
    second = *((u8 **)(base + 0xC));
    context = *((s32 *)(base + 4));
    D_004282F8 = context;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(context, 0x1000);
    D_00427EB8 = 0;
    if (first != 0) {
        advance_render_animation_node(first, 1.0f);
        collect_render_queue_records(first);
    }
    if (second != 0) {
        advance_render_animation_node(second, 1.0f);
        collect_render_queue_records(second);
    }
    pop_render_state_record();
    pop_render_state_mask();
    flush_render_queue_records();
    if ((*D_0058664E | *D_00586706) & 8) {
        *((float *)(*((u8 **)(base + 8)) + 0x10)) = 500.0f;
    }
    if (func_00230260(*((u8 **)(base + 8))) != 0xFF) {
        return;
    }
    context = *((s32 *)(base + 4));
    D_004282F8 = context;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(context, 0x1000);
    D_00427EB8 = 0;
    if (*((u8 **)(base + 0xC)) == 0) {
        *((u8 **)(base + 0xC)) =
            acquire_render_record_node(*((void **)(*((u8 **)(*((u8 **)base) + 0x1C)) + 0x74)), 0.0f);
    }
    set_task_callback(arg0, func_00267AE0);
}
