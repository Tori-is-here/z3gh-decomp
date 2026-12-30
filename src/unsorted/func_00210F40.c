#include "m2c_prelude.h"

/* func_0020DC10(slot) takes the effect slot, but retail calls it right after func_0020E410(slot)
   without setting $a0 again: that leaf leaves the slot in $a0. The call below reproduces this;
   the declaration is left without a prototype so it claims nothing about the parameter. */
void func_0020DC10();
M2C_UNK func_0020E410();
extern void *g_render_data_base;
extern u8 D_0051E750[];

void func_00210F40(s32 arg0)
{
    void *temp_a0;
    if (*(((s8 *)g_render_data_base) + 0x89b5) != 1) {
        temp_a0 = D_0051E750 + (arg0 * 0x21 * 4 + arg0) * 0x40;
        if (*((s32 *)(((s8 *)temp_a0) + 0x94)) != 0) {
            switch (*((s32 *)(((s8 *)temp_a0) + 0x9C))) {
            case 0:
                return;
            }

            func_0020E410();
            func_0020DC10();
        }
    }
}
