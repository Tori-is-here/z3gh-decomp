#include "m2c_prelude.h"

s32 advance_pseudorandom_state();
f32 measure_maximum_context_planar_distance();
extern M2C_UNK D_00541920[];

typedef struct {
    s8 pad_0[0x50];
    f32 unk_50;
} S_temp_s0;
typedef struct {
    s8 pad_0[0x8];
    u8 *unk_8;
    s8 pad_C[0x10];
    s16 unk_1C;
} S_temp_s2;
typedef struct {
    s8 pad_0[0x10F];
    u8 unk_10F;
    u8 unk_110;
} S_temp_s1;
typedef struct {
    s8 pad_0[0x1350];
    s32 unk_1350;
    s8 pad_1354[0xCAF];
    s8 unk_2003;
} S_temp_s3;

s32 try_enter_character_resource_action_mode_6(u8 *arg0)
{
    f32 temp_f0;
    int var_s0;
    S_temp_s0 *temp_s0;
    S_temp_s2 *temp_s2;
    S_temp_s1 *temp_s1;
    S_temp_s3 *temp_s3;
    unsigned int new_var2;
    temp_s0 = *((u8 **)(arg0 + 0x1354));
    temp_s3 = temp_s0;
    temp_s2 = ((u8 *)D_00541920) + ((s32)(*((s32 *)(((s8 *)arg0) + 0x1350)))) * 0xC0;
    temp_s1 = ((S_temp_s2 *)(((u8 *)D_00541920) + ((s32)(*((s32 *)(((s8 *)arg0) + 0x1350)))) * 0xC0))->unk_8;
    temp_s0 = ((u8 *)D_00541920) + temp_s3->unk_1350 * 0xC0;
    temp_f0 = measure_maximum_context_planar_distance(0, D_00541920, *((s32 *)(arg0 + 0x1350)));
    if (temp_s3->unk_2003 != 0 && temp_f0 < 20.0f &&
        !(*((f32 *)(arg0 + 0xCB8)) - *((f32 *)(arg0 + 0x184c)) < 10.0f)) {
        var_s0 = temp_s1->unk_10F;
        if (!(temp_s0->unk_50 < 90.0f)) {
            var_s0 = temp_s1->unk_110;
        }
        new_var2 = advance_pseudorandom_state(0x20);
        if (new_var2 / 10 % 100U < var_s0) {
            temp_s2->unk_1C = 6;
            return 1;
        }
    }
    return 0;
}
