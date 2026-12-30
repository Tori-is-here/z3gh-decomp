#include "m2c_prelude.h"
#include "vu_inline.h"

void func_001C47C0(u8 *a, f32 *b);
void apply_character_animation_constraint_transform(u8 *a, s32 b);
f32 scale_normalize_xyz_copy_and_return_length(f32 *a, f32 *b, f32 s);
void update_character_contact_query_state(u8 *a, s32 b);
extern u8 *D_00428160;

extern const f32 D_00420804[];
void func_001BFDF0(u8 *arg0)
{
    f32 v[4] __attribute__((aligned(16)));
    f32 temp_f20;
    f32 var_f1;
    u8 *temp_v1;
    temp_f20 = *((f32 *)(D_00428160 + 0x8930)) * *((f32 *)(arg0 + 0xC9C));
    func_001C47C0(arg0, v);
    var_f1 = *((f32 *)(arg0 + 0xB64));
    if (var_f1 == 0.0f) {
        var_f1 = 0.1f;
    }
    if (*((s32 *)(*((u8 **)(arg0 + 0xB80)) + 0x50)) == 0x69) {
        var_f1 *= D_00420804[0];
    }
    v[1] *= 0.5f;
    scale_normalize_xyz_copy_and_return_length(v, v, var_f1 * temp_f20);
    temp_v1 = arg0 + 0x40;
    vu_subtract(temp_v1, temp_v1, v);
    apply_character_animation_constraint_transform(arg0, -1);
    update_character_contact_query_state(arg0, 0);
    if (*(((s8 *)arg0) + 0x1FF9) == 0) {
        *((f32 *)(arg0 + 0x44)) = *((f32 *)(arg0 + 0x1848));
    }
    *((s32 *)(arg0 + 0x17BC)) = 0x3DCCCCCD;
}
