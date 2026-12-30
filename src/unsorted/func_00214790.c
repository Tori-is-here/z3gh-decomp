#include "m2c_prelude.h"
#include <stdint.h>
#include "vu_matrix_state.h"
#include "vu_inline.h"
extern s32 D_00427EB8;
extern u8 *D_00428160;
void set_resource_translation_context(u8 *, s32);
void set_descriptor_context_pointer(void *);
void func_0020F600(void *,void *,s32,float);
void func_0020C410(const void *);
void dispatch_descriptor_record_phase_callbacks(u8 *);
void func_0020C300(void);

void func_00214790(void *task)
{
    float sp50[4] __attribute__((aligned(16)));
    float sp40[4] __attribute__((aligned(16)));
    s16 index;
    u8 *context;
    void *descriptor;
    s32 flags;
    u8 *record;
    u8 *base;
    u8 *matrix;
    u8 *p;
    u8 *q;
    u8 *r;
    record = ((u8 *)task) + 0x20;
    index = *((s16 *)(((u8 *)task) + 0x1c));
    base = (u8 *)(D_00428160 + index * 0x2030 + 0x830u);
    if (*((u8 **)(((u8 *)task) + 0x10))) {
        D_00427EB8 = 0;
        context = *((u8 **)(record + 0x20));
        if (context)
            set_resource_translation_context(context, *((s32 *)(record + 0x28)));
        descriptor = *((void **)(record + 0x24));
        if (descriptor)
            set_descriptor_context_pointer(descriptor);
        push_vu_register_state(0);
        flags = *((s32 *)(record + 0x2c));
        if (flags & 1) {
            if (flags & 0x40)
                func_0020F600(&sp50, *((u8 **)(base + 0x1354)), *((s32 *)(record + 0x3c)),
                             *((float *)(record + 8)));
            else
                func_0020F600(&sp50, base, *((s32 *)(record + 0x3c)), *((float *)(record + 8)));
            matrix = D_00428160 + 0x60;
            vu_load_transform(matrix);
            {
                u8 *p = *((u8 **)(D_00428160 + 0x264));
                u8 *r = (u8 *)(&sp40);
                u8 *q = (u8 *)(&sp50);
                vu_subtract(r, p, q);
            }
            func_0020C410(&sp40);
            copy_vu_matrix_stack_top_or_load(0);
            {
                u8 *p = (u8 *)(&sp50);
                vu_translate(p);
            }
        } else {
            matrix = D_00428160 + 0x60;
            vu_load_transform(matrix);
            r = (u8 *)(&sp40);
            q = (u8 *)(base + *((u32 *)(record + 0x3c)) * 16u + 0x650u);
            p = *((u8 **)(D_00428160 + 0x264));
            vu_subtract(r, p, q);
            func_0020C410(&sp40);
            copy_vu_matrix_stack_top_or_load(0);
            {
                u8 *p = (u8 *)(base + *((u32 *)(record + 0x3c)) * 16u + 0x650u);
                vu_translate(p);
            }
        }
        dispatch_descriptor_record_phase_callbacks(*((u8 **)(((u8 *)task) + 0x10)));
        func_0020C300();
        pop_vu_register_states(1);
    }
}
