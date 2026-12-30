#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_0026F9A0();
M2C_UNK func_0026FAE0();
M2C_UNK func_0027F040();
u32 advance_pseudorandom_state(s32);
s32 query_render_animation_mask(s32 arg0, f32 arg1);
extern M2C_UNK D_0040BD60[];
extern f32 D_0042803C;
extern u8 *D_0042838C;
extern M2C_UNK *D_00428390;
extern void func_00270080();

void func_00270AE0(u8 *arg0)
{
    s32 *s1;
    s32 *s0;
    u8 *p;
    s1 = (s32 *)(arg0 + 0x30);
    func_0026F9A0();
    func_0026FAE0();
    p = D_0042838C;
    s0 = (s32 *)(p + 0x120);
    if (query_render_animation_mask((*((s32 **)(*((u8 **)(p + 0x24)) + 0x1C)))[*s0],
                                    *((s32 *)(p + 0x128)) * D_0042803C) == 0xFF) {
        D_00428390 = D_0040BD60;
        D_0042838C[0x5D] = advance_pseudorandom_state(0x20) % 3U == 0;
        s0[0] = (D_0042838C[0x5D] & 1) ? (0x10) : (0x14);
        s0[2] = 0;
        s0[4] = 1;
        s0[5] = 1000;
        p = D_0042838C;
        *((s32 *)(p + 0x180)) = (p[0x5D] & 1) ? (0x63) : (0x62);
        *((s32 *)(p + 0x188)) = 0;
        *((s32 *)(p + 0x190)) = -1;
        *s1 = 0;
        func_0027F040();
        set_task_callback(arg0, func_00270080);
    }
}
