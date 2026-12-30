#include "m2c_prelude.h"
#include "vu_inline.h"

M2C_UNK memset_00125858();
extern s64 D_0040F620[];
extern s32 g_shared_state_mask_context;
extern s8 D_00428074;
extern u8 *D_00428160;

typedef struct { f32 v[4]; } Vec4 __attribute__((aligned(16)));

static inline f32 frame_step(void) { if (D_00428160 != 0) { return *(f32 *) ((u8 *) D_00428160 + 0x8930); } return (D_00428074 != 3) ? 1.0f : 1.2f; }
void initialize_atr_effect_kind_1_slot(u8 *arg0)
{
    f32 var_f1;
    u8 *temp_s1;
    s16 temp_a3;
    u8 *temp_s0;
    u8 *temp_s4;
    u8 *temp_s3;
    temp_a3 = *((s16 *)(arg0 + 0x3E));
    temp_s0 = *((u8 **)arg0);
    temp_s1 = (u8 *)(g_shared_state_mask_context + temp_a3 * 0xF80);
    temp_s4 = temp_s1 + 0xF40;
    temp_s3 = temp_s1 + 0xF00;
    memset_00125858(temp_s1, 0, 0xF80, temp_a3);
    *((u8 **)(temp_s1 + 0x34)) = temp_s4;
    *((u8 **)(temp_s4 + 0x38)) = temp_s1;
    *((u8 **)(temp_s1 + 0x38)) = temp_s3;
    *((u8 **)(temp_s3 + 0x34)) = temp_s1;
    vu_copy(temp_s1, *((u8 **)(arg0 + 0xC)));
    var_f1 = frame_step();
    *((f32 *)(temp_s1 + 0x30)) = *((s32 *)(temp_s0 + 0x5C)) * var_f1;
    *((s32 *)(temp_s1 + 0x3C)) = 0;
    *((s16 *)(arg0 + 0x5C)) = 1;
    *((s32 *)(arg0 + 0x40)) += 1;
    *((s64 *)(arg0 + 0x30)) = D_0040F620[*((s32 *)(temp_s0 + 0x78))];
    if (*((s32 *)(temp_s0 + 0x40)) > 4) {
        *((s32 *)(temp_s0 + 0x40)) = 4;
    }
    *((s64 *)(arg0 + 0x50)) = D_0040F620[*((s32 *)(temp_s0 + 0x40))];
}
