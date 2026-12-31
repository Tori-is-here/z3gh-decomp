#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Character { u8 unknown_0000[0x660]; f32 target[4]; u8 unknown_0670[0xCE4]; struct Character *opponent; u8 unknown_1358[0x44C]; s16 yaw; } Character;
typedef struct Setup { u8 unknown_00[0xE0]; s16 kind; } Setup;
extern u32 advance_pseudorandom_state(s32);
extern f32 length_xyz(const void *);
extern f32 atan2f(f32, f32);
extern void normalize_vector3_in_place(void *);
extern void motion_float_angles_to_quaternion(void *, f32, f32, f32);
static inline f32 random_unit(void)
{
    return (f32)advance_pseudorandom_state(0x20) / 4294967296.0f;
}
static inline f32 get_pitch(f32 *direction)
{
    f32 height = direction[1];

    direction[1] = 0.0f;
    return -atan2f(height, length_xyz(direction));
}
void func_0024D450(void *rotation, f32 *origin, Character *character, Setup *setup)
{
    f32 direction[4];
    f32 target[4];
    f32 pitch;
    f32 yaw;

    if (setup->kind == 1) {
        vu_copy(target, character->opponent->target);
        target[0] += 30.0f * (0.5f - random_unit());
        target[2] += 30.0f * (0.5f - random_unit());
        vu_subtract(direction, target, origin);
        pitch = get_pitch(direction);
        normalize_vector3_in_place(direction);
        yaw = atan2f(direction[2], direction[0]) - 1.5707964f;
        motion_float_angles_to_quaternion(rotation, pitch, 3.1415927f * character->yaw / 32768.0f, yaw);
    } else {
        vu_subtract(direction, character->opponent->target, origin);
        motion_float_angles_to_quaternion(rotation, get_pitch(direction), 3.1415927f * character->yaw / 32768.0f, 0.0f);
    }
}
