#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void func_001E46B0(void *, void *);
extern void func_0024D6B0(void *, void *, u8 *, s32, f32);
extern void save_vu_matrix_and_load_optional(void *);
extern void apply_quaternion_transform_to_vu_matrix(void *, void *);
void func_0024E040(f32 *direction, void *origin, u8 *character, s32 mode, f32 limit)
{
    f32 rotation[4];
    f32 difference[4];
    f32 target[4];

    vu_copy(target, origin);
    func_001E46B0(*(void **)(character + 0x1354), target);
    vu_subtract(difference, target, origin);
    func_0024D6B0(rotation, difference, character, mode, 30.0f);
    direction[0] = 0.0f;
    direction[1] = 0.0f;
    direction[2] = 1.0f;
    direction[3] = 1.0f;
    save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
    apply_quaternion_transform_to_vu_matrix(rotation, 0);
    vu_transform_direction(direction, direction);
    vu_restore_transform();
}
