#include "m2c_prelude.h"
#include "vu_inline.h"

/* func_0020DC10(slot) takes the effect slot, but retail calls it right after func_0020E410(slot)
   without setting $a0 again: that leaf leaves the slot in $a0. The call below reproduces this;
   the declaration is left without a prototype so it claims nothing about the parameter. */
void func_0020DC10();
void func_0020E410(u8 *);
void func_0020F100(s32, s32 *);
s32 find_motion_factory_entry(s32, s32 *);
void save_vu_matrix_and_load_optional(u8 *);
void transform_vectors_with_vu_matrix(s32);
extern s32 D_00428160;
extern u8 D_0051E750[];

void func_00213D50(u8 *arg0)
{
    s32 sp40[8];
    u8 *s2;
    u8 *s1;
    u8 *s0;
    u8 *t;
    s32 idx;
    s2 = arg0 + 0x20;
    s1 = ((u8 *)(D_00428160 + *((s16 *)(arg0 + 0x1C)) * 0x2030)) + 0x830;
    s0 = D_0051E750 + *((s16 *)(arg0 + 0x66)) * 0x2140;
    func_0020F100(*((s16 *)(arg0 + 0x5C)), sp40);
    if (*((s32 *)(s0 + 0x94)) != 0 && *((s32 *)(s0 + 0x9C)) != 0) {
        if (((s32)(*((s32 *)(s2 + 0x2C)) & 0x80)) != 0) {
            func_0020F100(*((s16 *)(s2 + 0x3C)), sp40);
            if (*((s16 *)(s2 + 0x4C)) != 0) {
                idx = find_motion_factory_entry(*((s32 *)(*((u8 **)(*((u8 **)(s1 + 0x1354)) + 0xB88)) + 4)),
                                                sp40);
                t = *((u8 **)(s1 + 0x1354));
                save_vu_matrix_and_load_optional(t);
                transform_vectors_with_vu_matrix(*((s32 *)(*((u8 **)(t + 0xB88)) + 0x408)) + (idx << 6));
                vu_store_transform(s0 + 0x40);
                vu_restore_transform();
            } else {
                idx = find_motion_factory_entry(*((s32 *)(*((u8 **)(s1 + 0xB88)) + 4)), sp40);
                save_vu_matrix_and_load_optional(s1);
                transform_vectors_with_vu_matrix(*((s32 *)(*((u8 **)(s1 + 0xB88)) + 0x408)) + (idx << 6));
                vu_store_transform(s0 + 0x40);
                vu_restore_transform();
            }
        }
        func_0020E410(s0);
        func_0020DC10();
    }
}
