#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Flare { u8 *output; u8 unknown_04[0x14]; f32 **directions; f32 angle; u8 unknown_20[8]; f32 time; } Flare;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern s32 is_render_feature_bit_0_set(void);
extern f32 get_render_scalar_value(void);
extern f32 *get_active_render_direction_pair(void);
extern f32 *get_derived_render_direction(void);
extern f32 normalize_vector3_in_place(void *);
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern f32 sinf(f32);
extern void func_0013BF10(f32);
extern void func_00142D30(f32 *, f32 *, f32 *, s32);
static inline void set_vector(f32 *vector, f32 x, f32 y, f32 z, f32 w)
{
    vector[0] = x;
    vector[1] = y;
    vector[2] = z;
    vector[3] = w;
}
void func_0023AF60(Flare *flare)
{
    f32 rotation[4];
    f32 direction[4];
    Vector up = {0.0f, 0.0f, 1.0f, 1.0f};
    f32 *pair;
    f32 time;
    f32 rate;
    f32 low;

    if (!is_render_feature_bit_0_set())
        flare->time += get_render_scalar_value();
    vu_clear(rotation);
    pair = flare->directions ? *flare->directions : 0;
    if (pair == 0)
        pair = get_active_render_direction_pair();
    if (pair != 0) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        up.w = 1.0f;
        vu_subtract(direction, pair, pair + 4);
        normalize_vector3_in_place(direction);
        build_half_angle_quaternion(rotation, (f32 *)&up, direction);
    } else {
        vu_negate(&up, get_derived_render_direction());
    }
    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    time = flare->time / 10.0f;
    rate = sinf(1.5707964f * (time - (s32)time));
    low = -2.5f * flare->angle;
    func_0013BF10(3.1415927f * (2.0f * (low * (1.0f - rate) + 2.5f * flare->angle * rate)) / 360.0f);
    vu_transform_direction(&up, &up);
    pop_vu_register_states(1);
    func_00142D30(direction, (f32 *)&up, rotation, 0);
    {
        u8 *output = flare->output;
        vu_copy(output + 0x10, direction);
    }
}
