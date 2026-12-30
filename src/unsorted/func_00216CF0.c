#include "m2c_prelude.h"
#include "vu_inline.h"

M2C_UNK func_0020C030();
s32 func_0020D360();
s32 func_0020D490();
s32 func_0020D630();
u8 * func_00217720(s16, s16);
s32 create_ordered_resource_record_with_children();
M2C_UNK memset_00125858();
extern s8 D_00428074;
extern u8 *D_00428160;
extern void func_00214670();
extern void func_00214B00();

typedef struct {
    s8 pad_0[0x50];
    s16 unk_50;
    s8 pad_52[0x8];
    s16 unk_5A;
    s8 pad_5C[0x10];
    u8 *unk_6C;
    s32 unk_70;
    s32 unk_74;
    s8 pad_78[0x20];
    s16 unk_98;
} S_arg0;

void func_00216CF0(S_arg0 *arg0)
{
    s8 *new_var;
    M2C_UNK var_a1;
    f32 var_f1;
    s16 temp_a2;
    f32 new_var5;
    s32 temp_a0_2;
    s32 context;
    u8 *temp_v0;
    s32 temp_v0_2;
    s64 new_var3;
    s64 temp_a0;
    u8 *temp_s1;
    temp_v0 = func_00217720(*((s16 *)(arg0->unk_6C + 0x1350)), arg0->unk_50);
    if (temp_v0 != 0) {
        new_var = arg0;
        *((M2C_UNK **)(temp_v0 + 8)) = &func_00214670;
        *((M2C_UNK **)(temp_v0 + 0xC)) = &func_00214B00;
        new_var5 = *((f32 *)(new_var + 0x84));
        temp_s1 = temp_v0 + 0x20;
        *((f32 *)(temp_v0 + 0x18)) = new_var5;
        memset_00125858(temp_s1, 0, 0x50);
        context = *((s32 *)(*((u8 **)(new_var + 0x6C)) + 0x1350));
        new_var3 = *((s16 *)(new_var + 0x50));
        temp_v0_2 = func_0020D630(context, *((s16 *)(new_var + 0x96)), *((s16 *)(new_var + 0xA2)));
        if (temp_v0_2 != 0) {
            temp_a0 = new_var3 << 0x30 >> 0x30;
            switch (temp_a0) {
            case 0x1:
                if (context != 0) {
                    var_a1 = 0x04000020;
                } else {
                    var_a1 = 0x04000010;
                }
                break;

            case 0x2:
                if (context != 0) {
                    var_a1 = 0x04000008;
                } else {
                    var_a1 = 0x04000004;
                }
                break;

            case 0x4:
                if (context != 0) {
                    var_a1 = 0x400020;
                } else {
                    var_a1 = 0x400010;
                }
                break;

            case 0x8:
                var_a1 = 0x400008;
                break;

            case 0x10:
                var_a1 = 0x04000002;
                break;

            case 0x400:
                var_a1 = 0x04000040;
                break;

            case 0x800:
                if (context != 0) {
                    var_a1 = 0x04000100;
                } else {
                    var_a1 = 0x04000080;
                }
                break;

            default:
                var_a1 = 0;
                break;
            }

            *((s32 *)(temp_v0 + 0x10)) = create_ordered_resource_record_with_children(temp_v0_2, var_a1, 0);
        }
        temp_v0_2 = *((s32 *)(*((u8 **)(new_var + 0x6C)) + 0x1350));
        *((s32 *)(temp_s1 + 0x20)) =
            func_0020D630(temp_v0_2, *((s16 *)(new_var + 0x94)), *((s16 *)(new_var + 0xA0)));
        *((s32 *)(temp_s1 + 0x28)) =
            func_0020D360(temp_v0_2, *((s16 *)(new_var + 0x94)), *((s16 *)(new_var + 0xA0)));
        temp_a2 = *((s16 *)(new_var + 0xA4));
        if (temp_a2 > 0) {
            *((s32 *)(temp_s1 + 0x24)) = func_0020D490(temp_v0_2, arg0->unk_98, temp_a2);
        } else {
            *((s32 *)(temp_s1 + 0x24)) = 0;
        }
        temp_a0_2 = *((s32 *)(temp_v0 + 0x10));
        if (temp_a0_2 != 0) {
            if (arg0->unk_74 & 0x10) {
                func_0020C030(temp_a0_2, ((u8 *)arg0) + 0x40, 0);
            }
            vu_copy(temp_s1, arg0);
            {
                u8 *vu_ptr1;
                u8 *vu_ptr0;
                vu_ptr0 = ((u8 *)arg0) + 0x30;
                vu_ptr1 = temp_s1 + 0x10;
                asm {
                    lqc2 vf1, 0(vu_ptr0)
                    sqc2 vf1, 0(vu_ptr1)
                }
            }
            if (D_00428160 != 0) {
                var_f1 = *((f32 *)(D_00428160 + 0x8930));
            } else {
                var_f1 = (D_00428074 != 3) ? (1.0f) : (1.2f);
            }
            *((f32 *)(temp_s1 + 0x30)) = *((f32 *)(new_var + 0x80)) * var_f1;
            *((s16 *)(temp_s1 + 0x48)) = arg0->unk_5A;
            *((s16 *)(temp_s1 + 0x4A)) = *((s16 *)(new_var + 0x5C));
            *((s32 *)(temp_s1 + 0x34)) = arg0->unk_70;
            *((s16 *)(temp_s1 + 0x44)) = *((s32 *)(new_var + 0x68));
        }
    }
}
