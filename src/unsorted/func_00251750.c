#include "m2c_prelude.h"
#include "vu_inline.h"
u8 *func_0020D630(s32,s32,s32);
s32 func_0020D360(s32,s32,s32);
u8 *func_0020D490(s32,s32,s32);
void set_resource_translation_context(const void *,u32);
void set_descriptor_context_pointer(void *);
s32 push_vu_register_state(const void *);
void func_0020C410(const void *);
void copy_vu_matrix_stack_top_or_load(void *);
void dispatch_descriptor_record_phase_callbacks(void *);
s32 pop_vu_register_states(u32);
void func_0020C300(void);
extern u8 * g_render_data_base;
typedef struct { u8 pad[0x10]; u8 position[0x10]; u8 pad2[0x24]; u8 *descriptor; } Object;
void func_00251750(Object *arg0)
{
    u128 sp50;
    u8 *params;
    s32 resource;
    u8 *temp_s1;
    u8 *descriptor;
    u8 *matrix;
    params = *((u8 **)(((u8 *)arg0) + 0xC));
    resource = *((s32 *)(*((u8 **)(((u8 *)arg0) + 8)) + 0x1350));
    temp_s1 = func_0020D630(resource, *((s16 *)(params + 0x20)), *((s16 *)(params + 0x22)));
    set_resource_translation_context(
        temp_s1, func_0020D360(resource, *((s16 *)(params + 0x20)), *((s16 *)(params + 0x22))));
    descriptor = func_0020D490(resource, *((s16 *)(params + 0x5A)), *((s16 *)(params + 0x60)));
    if (descriptor) {
        set_descriptor_context_pointer(descriptor);
    }
    if (arg0->descriptor) {
        push_vu_register_state(0);
        matrix = g_render_data_base + 0x60;
        vu_load_transform(matrix);
        matrix = *((u8 **)(g_render_data_base + 0x264));
        vu_subtract(&sp50, matrix, ((u8 *)arg0) + 0x10);
        func_0020C410(&sp50);
        copy_vu_matrix_stack_top_or_load(0);
        matrix = arg0->position;
        vu_translate(matrix);
        dispatch_descriptor_record_phase_callbacks(arg0->descriptor);
        pop_vu_register_states(1);
        func_0020C300();
    }
}
