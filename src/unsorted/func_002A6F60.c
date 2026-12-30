#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
M2C_UNK set_render_record_value(s32, s32, float);
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_0042847C;

typedef struct {
    s32 unk_0;
    s32 unk_4;
    s8 pad_8[0x14];
    s32 unk_1C;
    s8 pad_20[0x4];
    s32 unk_24;
    s32 unk_28;
} S_temp_s1;

void func_002A6F60(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    S_temp_s1 *temp_s1;
    long long new_var2;
    s32 *temp_a2;
    s32 temp_a0;
    s8 *new_var;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a3;
    s32 temp_s1_2;
    s32 temp_s4;
    u8 *temp_s0;
    if (*((s32 *)D_0042847C) == 0 || *((s32 *)(D_0042847C + 0xC)) == 0)
        return;
    temp_a3 = *((s32 *)(D_0042847C + 0x50));
    temp_a2 = (int *)(temp_a3 + arg0 * 4);
    temp_a0_2 = arg1 * 0x2C;
    temp_s0 = (unsigned char *)(*((s32 *)(D_0042847C + 0x5c)) + arg1 * 0x30);
    temp_s1 = (S_temp_s1 *)(*temp_a2 + temp_a0_2);
    temp_s1->unk_0 = arg2;
    temp_s1->unk_4 = arg3;
    new_var = (s8 *)temp_s0;
    temp_s1->unk_24 = 0;
    temp_s1->unk_28 = 0;
    if (arg2 >= 0) {
        temp_s4 = *((s32 *)(temp_s0 + 0x20));
        temp_a1 = *((s32 *)(new_var + 0x1C));
        temp_a0 = *((s32 *)(new_var + 0x18));
        D_004282F8 = temp_a0;
        D_00428300 = temp_a1;
        D_004282FC = temp_s4;
        set_resource_translation_context(temp_a0, temp_a1, temp_a2, temp_a3);
        D_00427EB8 = temp_s4;
        temp_s1->unk_1C = acquire_render_record_node(
            *((s32 *)(*((s32 *)(*((u8 **)(new_var + 0x14)) + 0x1C)) + arg2 * 4)), 0);
        set_render_record_value(temp_s1->unk_1C, 1, 0);
    }
    if (arg3 >= 0) {
        temp_s1_2 = *((s32 *)(new_var + 0x20));
        temp_a1_2 = *((s32 *)(new_var + 0x1C));
        temp_a0_2 = *((s32 *)(new_var + 0x18));
        D_004282F8 = temp_a0_2;
        D_00428300 = temp_a1_2;
        D_004282FC = temp_s1_2;
        set_resource_translation_context(temp_a0_2, temp_a1_2);
        D_00427EB8 = temp_s1_2;
        if (((void *)(*((s32 *)(new_var + 0x10)))) == 0) {
            *((s32 *)(new_var + 0x10)) = build_render_node_from_source(
                new_var2 = *((s32 *)(*((s32 *)(*((u8 **)(temp_s0 + 0x14)) + 0x14)) + arg3 * 4)), 0);
        }
        set_render_record_value(*((s32 *)(temp_s0 + 0x10)), 1, 0);
    }
}
