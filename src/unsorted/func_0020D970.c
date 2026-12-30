#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_0020D970 (.L0020B5E0). */

M2C_UNK func_0013BD60();
M2C_UNK func_0020F100();
void func_0020F600(void *out, const void *actor_record, s32 joint, f32 scale);
extern void func_0020F8C0(void *output, const void *source, const void *position, s32 mode);
s32 find_motion_factory_entry();
M2C_UNK save_vu_matrix_and_load_optional();
M2C_UNK transform_vectors_with_vu_matrix();
extern s32 D_00428160;
extern M2C_UNK D_0053FB50[];

void func_0020D970(u8 *arg0)
{
    u8 *new_var2;
    char motion_name[32] __attribute__((aligned(16)));
    s8 *new_var3;
    s16 temp_v1;
    s32 temp_s3_3;
    u32 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s0_3;
    u8 *temp_s1;
    u8 *temp_s2;
    u8 *temp_s3;
    u8 *temp_s3_2;
    u8 *temp_v0;
    temp_s2 = arg0 + 0x20;
    temp_s0 = arg0 + 0x20;
    temp_s1 = ((u8 *)D_0053FB50) + *temp_s0 * 0xC0;
    temp_s0 = (unsigned char *)(D_00428160 + *((s16 *)(arg0 + 0x1C)) * 0x2030 + 0x830);
    new_var3 = arg0 + 0x20;
    switch (*((s16 *)(arg0 + 0x3C))) {
    case 5:
        func_0020F600(temp_s1, temp_s0, *((s32 *)(temp_s2 + 0x10)), *((f32 *)(temp_s1 + 0x18)));
        temp_s3 = ((u8 *)D_0053FB50) + *((s32 *)new_var3) * 0xC0 + 0x50;
        save_vu_matrix_and_load_optional(temp_s3);
        asm volatile {
            lqc2 vf31, 0(temp_s1)
            sqc2 vf28, 0(temp_s3)
            sqc2 vf29, 0x10(temp_s3)
            sqc2 vf30, 0x20(temp_s3)
            sqc2 vf31, 0x30(temp_s3)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
        break;

    case 10:
        func_0020F600(temp_s1, *((u8 **)(((s8 *)temp_s0) + 0x1354)), *((s32 *)(temp_s2 + 0x10)),
                     *((f32 *)(temp_s1 + 0x18)));
        temp_s3_2 = ((u8 *)D_0053FB50) + *((s32 *)new_var3) * 0xC0 + 0x50;
        save_vu_matrix_and_load_optional(temp_s3_2);
        asm volatile {
            lqc2 vf31, 0(temp_s1)
            sqc2 vf28, 0(temp_s3_2)
            sqc2 vf29, 0x10(temp_s3_2)
            sqc2 vf30, 0x20(temp_s3_2)
            sqc2 vf31, 0x30(temp_s3_2)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }

    temp_v1 = *((s16 *)(temp_s2 + 0x1E));
    switch (temp_v1) {
    case 0:

    case 1:

    case 2:

    case 3:

    case 4:
        break;

    case 6:
        func_0020F8C0(temp_s1 + 0x50, 0, temp_s1, 7);
        temp_s0_2 = ((u8 *)D_0053FB50) + *((s32 *)new_var3) * 0xC0 + 0x50;
        save_vu_matrix_and_load_optional(temp_s0_2);
        func_0013BD60(temp_s1 + 0x30);
        asm volatile {
            sqc2 vf28, 0(temp_s0_2)
            sqc2 vf29, 0x10(temp_s0_2)
            sqc2 vf30, 0x20(temp_s0_2)
            sqc2 vf31, 0x30(temp_s0_2)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
        break;

    case 5:
        func_0020F100((s16)(*((s32 *)(temp_s2 + 0x10))), motion_name);
        temp_s3_3 = find_motion_factory_entry(
            *((s32 *)(*((u8 **)(((s8 *)temp_s0) + (0xB88 & 0xFFFFFFFFFFFFFFFFu))) + 4)), motion_name);
        save_vu_matrix_and_load_optional(temp_s0);
        transform_vectors_with_vu_matrix(*((s32 *)(*((u8 **)(((s8 *)temp_s0) + 0xB88)) + 0x408)) +
                                         (temp_s3_3 << 6));
        temp_v0 = temp_s1 + 0x50;
        asm volatile {
            sqc2 vf28, 0(temp_v0)
            sqc2 vf29, 0x10(temp_v0)
            sqc2 vf30, 0x20(temp_v0)
            sqc2 vf31, 0x30(temp_v0)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
        temp_s0_3 = ((u8 *)D_0053FB50) + *((s32 *)new_var3) * 0xC0;
        temp_s0_3 += 0x50;
        save_vu_matrix_and_load_optional(temp_s0_3);
        func_0013BD60(temp_s1 + 0x30);
        new_var2 = temp_s0_3;
        asm volatile {
            sqc2 vf28, 0(new_var2)
            sqc2 vf29, 0x10(new_var2)
            sqc2 vf30, 0x20(new_var2)
            sqc2 vf31, 0x30(new_var2)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }
}
