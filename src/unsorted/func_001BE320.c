#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct { f32 x, y, z, w; } V4;

void func_001C47C0(u8 *, V4 *);
void apply_character_animation_constraint_transform(u8 *, s32);
f32 scale_normalize_xyz_copy_and_return_length(V4 *, V4 *, f32);
void update_character_contact_query_state(u8 *, s32);
extern u8 *D_00428160;

extern const f32 D_00420804[];
void func_001BE320(u8 *arg0)
{
    f32 temp_f20;
    f32 var_f1;
    u8 *temp_v1;
    V4 *v;
    temp_f20 = *((f32 *)(D_00428160 + 0x8930)) * *((f32 *)(arg0 + 0xC9C));
    func_001C47C0(arg0, (V4 *)(arg0 + 0xD0));
    var_f1 = *((f32 *)(arg0 + 0xB64));
    if (var_f1 == 0.0f) {
        var_f1 = 3.0f;
    }
    if (*((s32 *)(*((u8 **)(arg0 + 0xB80)) + 0x50)) == 0x69) {
        var_f1 *= D_00420804[0];
    }
    v = (V4 *)(arg0 + 0xD0);
    v->x *= 0.4f;
    v->z *= 0.4f;
    scale_normalize_xyz_copy_and_return_length(v, v, var_f1 * temp_f20);
    temp_v1 = arg0 + 0x40;
    vu_add(temp_v1, temp_v1, arg0 + 0xD0);
    apply_character_animation_constraint_transform(arg0, -1);
    update_character_contact_query_state(arg0, 0);
    if (*(((s8 *)arg0) + 0x1FF9) == 0) {
        *((f32 *)(arg0 + 0x44)) = *((f32 *)(arg0 + 0x1848));
    }
    *((s32 *)(arg0 + 0x17BC)) = 0x3DCCCCCD;
}
