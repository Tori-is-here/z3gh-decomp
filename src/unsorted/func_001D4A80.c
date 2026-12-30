#include "m2c_prelude.h"

void func_001D4790(void *);
void func_001D48E0(void *);
f32 get_render_scalar_value(void);
s32 is_render_feature_bit_0_set(void);
extern s32 D_00428180;

void func_001D4A80(void *arg0, s32 arg1)
{
    u8 *node;
    void **table;
    u8 *dst40;
    u8 *dst;
    u8 *src;
    if (!arg0 || !(*((void **)arg0))) {
        return;
    }
    D_00428180 = arg1;
    if (is_render_feature_bit_0_set() || get_render_scalar_value() <= 0.0f) {
        node = *((u8 **)(((u8 *)arg0) + 4));
        table = *((void ***)arg0);
        do {
            src = node + 0xC0;
            dst = *((u8 **)(((u32)table) + (*((s16 *)(*((u8 **)(node + 0x128)) + 0x48)) << 2) + 8));
            dst40 = dst + 0x40;
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst40)
                lqc2 vf1, 0(node)
                lqc2 vf2, 0x10(node)
                lqc2 vf3, 0x20(node)
                lqc2 vf4, 0x30(node)
                sqc2 vf1, 0(dst)
                sqc2 vf2, 0x10(dst)
                sqc2 vf3, 0x20(dst)
                sqc2 vf4, 0x30(dst)
            }
            node = *((u8 **)(node + 0x124));
        } while (node);
    } else {
        if (*((s32 *)(*((u8 **)(((u8 *)arg0) + 0xC)) + 0x18)) & 0x10) {
            func_001D4790(arg0);
        } else {
            func_001D48E0(arg0);
        }
    }
}
