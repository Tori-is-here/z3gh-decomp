#include "m2c_prelude.h"
extern void *register_tcb(void *, s32, s32, s32, s32, void *);
extern s8 D_00428074;
extern void *g_render_data_base;
extern u8 D_00422708[];
extern void func_00261D50();
extern void func_0024B0F0(void *);
s32 func_00261E60(void *arg0, void *arg1)
{
    s32 *args = *(s32 **)((u8 *)arg1 + 0x2C);
    s32 x = args[2];
    s32 y = args[1];
    void *object = *(void **)((u8 *)g_render_data_base + 0x8974);
    void *tcb;
    u8 *data;
    f32 value;
    tcb = register_tcb(&func_00261D50, 0, args[0], 0x400, 0x800002, D_00422708);
    data = (u8 *)tcb + 0x30;
    if (g_render_data_base != 0) {
        value = *(f32 *)((u8 *)g_render_data_base + 0x8930);
    } else {
        value = (D_00428074 != 3) ? 1.0f : 1.2f;
    }
    *(f32 *)(data + 4) = -value;
    *(f32 *)(data + 8) = (f32)x;
    *(f32 *)(data + 12) = (f32)y;
    func_0024B0F0(object);
    return 1;
}
