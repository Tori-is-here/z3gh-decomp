#include "m2c_prelude.h"
extern void *register_tcb(void *, s32, s32, s32, s32, void *);
extern s8 D_00428074;
extern void *g_render_data_base;
extern u8 D_00422630[];
extern void func_00260E60();
s32 func_00260FA0(void *arg0, void *arg1)
{
    s32 *args = *(s32 **)((u8 *)arg1 + 0x2C);
    s32 x = args[5];
    s32 z = args[4];
    s32 w = args[3];
    s32 y = args[2];
    s32 flag = args[0];
    void *tcb;
    u8 *data;
    f32 value;
    tcb = register_tcb(&func_00260E60, 0, args[1], 0x400, 0x800002, D_00422630);
    data = (u8 *)tcb + 0x30;
    *(s32 *)data = x;
    if (g_render_data_base != 0) {
        value = *(f32 *)((u8 *)g_render_data_base + 0x8930);
    } else {
        value = (D_00428074 != 3) ? 1.0f : 1.2f;
    }
    *(f32 *)(data + 4) = -value;
    *(f32 *)(data + 8) = (f32)y;
    *(s32 *)(data + 0x10) = z;
    *(s32 *)(data + 0x14) = w;
    if (flag != 1) flag = 0;
    *(s32 *)(data + 0x18) = flag;
    return 1;
}
