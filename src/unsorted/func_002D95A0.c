#include "m2c_prelude.h"

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, D_00427EB8;
extern f32 D_0042803C;
extern void set_resource_translation_context(u8 *, s32);
extern void func_002D8FA0(void *);
extern void flush_render_queue_records(void);
extern void begin_fade_increment_and_set_ready(s32, void *);
void func_002D95A0(u8 *task)
{
    u8 *state = *(u8 **)(task + 0x30);
    u8 *resource = *(u8 **)(state + 4);
    D_004282F8 = resource;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x1000);
    D_00427EB8 = 0;
    func_002D8FA0(state);
    flush_render_queue_records();
    *(f32 *)(state + 0x50) -= D_0042803C;
    if (!(*(f32 *)(state + 0x50) <= 0.0f))
        return;
    begin_fade_increment_and_set_ready(-1, 0);
}
