#include "m2c_prelude.h"
#include "vu_inline.h"

/* Warning: missing "jr $ra" in last block of update_atr_effect_kind_1 (.L002C8878). */

M2C_UNK memset_00125858();
extern s32 g_shared_state_mask_context;
extern s8 D_00428074;
extern u8 *D_00428160;

typedef struct {
    s8 pad_0[0x38];
    u8 *unk_38;
} S_temp_s2;

static inline f32 frame_step(void) { if (D_00428160 != 0) { return *((f32 *) (((u8 *) D_00428160) + 0x8930)); } return (D_00428074 != 3) ? 1.0f : 1.2f; }
s32 update_atr_effect_kind_1(u8 *arg0)
{
    unsigned char *new_var9;
    f32 temp_f1;
    f32 var_f1;
    f32 var_f2;
    s32 new_var4;
    s32 temp_a0;
    s8 *new_var7;
    u8 *temp_s0;
    s8 *new_var3;
    s8 *new_var2;
    u8 *temp_s1;
    s8 *new_var;
    u8 *temp_s3;
    u8 *temp_v0;
    new_var4 = *((s16 *)(arg0 + 0x3E));
    temp_s0 = *((u8 **)arg0);
    temp_a0 = g_shared_state_mask_context + new_var4 * 0xF80;
    temp_s3 = (unsigned char *)(temp_a0 + (*((s16 *)(arg0 + 0x5C)) << 6));
    new_var9 = (unsigned char *)(temp_a0 + 0xF40);
    new_var2 = (s8 *)arg0;
    temp_s1 = (unsigned char *)(temp_a0 + 0xF00);
    new_var7 = (s8 *)new_var9;
    if (*((s16 *)(arg0 + 0x38)) & 0x8000) {
        return 1;
    }
    new_var3 = (s8 *)temp_s3;
    if (*((u8 **)(new_var3 + 0x34)) != 0) {
        temp_v0 = *((u8 **)(temp_s1 + 0x34));
        if (temp_s3 == temp_v0) {
            *((u8 **)(*((u8 **)(*((u8 **)(temp_s1 + 0x34)) + 0x34)) + 0x38)) = temp_s1;
            new_var = ((s8 *)(*((u8 **)(temp_s1 + 0x34)))) + 0x34;
            *((u8 **)(temp_s1 + 0x34)) = *((u8 **)new_var);
        }
    }
    memset_00125858(temp_s3, 0, 0x40);
    *((u8 **)(new_var3 + 0x34)) = (u8 *)new_var9;
    *((u8 **)(new_var3 + 0x38)) = *((u8 **)(new_var7 + 0x38));
    ((S_temp_s2 *)new_var9)->unk_38 = temp_s3;
    *((u8 **)(*((u8 **)(new_var3 + 0x38)) + 0x34)) = temp_s3;
    {
        u8 *vu_ptr0 = (u8 *)(*((s32 *)(arg0 + 0xC)));
        vu_copy(temp_s3, vu_ptr0);
    }
    {
        u8 *vu_ptr0 = temp_s3 + 0x20;
        vu_subtract(vu_ptr0, temp_s3, *((u8 **)(new_var3 + 0x38)));
    }
    var_f1 = frame_step();
    new_var4 = *((s32 *)(temp_s0 + 0x5C));
    *((f32 *)(new_var3 + 0x30)) = new_var4 * var_f1;
    *((s32 *)(new_var3 + 0x3C)) = *((s16 *)(arg0 + 0x5C));
    *((s16 *)(arg0 + 0x5C)) = (new_var4 = *((s16 *)(arg0 + 0x5C))) + 1;
    *((s32 *)(arg0 + 0x40)) = *((s32 *)(((s8 *)arg0) + 0x40)) + 1;
    new_var4 = *((s32 *)(temp_s0 + 0x5C));
    new_var = (s8 *)arg0;
    if (*((s32 *)(((s8 *)arg0) + 0x40)) >= new_var4) {
        *((s32 *)(new_var + 0x40)) = new_var4;
        new_var7 = (s8 *)(*((u8 **)(temp_s1 + 0x34)));
        new_var7 += 0x3C;
        *((s16 *)(new_var + 0x5C)) = *((s32 *)new_var7);
    }
    var_f2 = frame_step();
    temp_f1 = *((f32 *)(new_var2 + 0x20)) - var_f2;
    *((f32 *)(new_var + 0x20)) = temp_f1;
    if (temp_f1 < 0.0f) {
        *((f32 *)(arg0 + 0x20)) = 0.0f;
        *((s16 *)(new_var + 0x38)) = *((s16 *)(new_var + 0x38)) | ~0x7FFF;
    }
    return 0;
}
