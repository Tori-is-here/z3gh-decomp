#include "m2c_prelude.h"

typedef struct Character Character;

struct Character {
    u8 unknown_0000[0xB9C];
    s32 motion;
    u8 unknown_0BA0[0x7B4];
    Character *opponent;
    u8 unknown_1358[0x44C];
    s16 yaw;
    u8 unknown_17A6[0x102];
    f32 fall;
    u8 unknown_18AC[0x450];
    s32 number;
    u8 unknown_1D00[0x2F9];
    s8 is_free;
};

extern f32 atan2f(f32, f32);
extern f32 length_xyz(const void *);
extern void motion_float_angles_to_quaternion(void *, f32, f32, f32);

static inline f32 absolute(register f32 value)
{
    register f32 result;

    asm volatile { abs.s result, value }
    return result;
}

static inline f32 get_pitch(f32 *direction)
{
    f32 height = direction[1];

    direction[1] = 0.0f;
    return -atan2f(height, length_xyz(direction));
}

/* Keeps an angle within a number of degrees. */
static inline f32 limit_angle(f32 angle, f32 limit)
{
    if (absolute(360.0f * angle / 6.2831855f) > limit) {
        if (angle < 0.0f) {
            limit = -limit;
            angle = 3.1415927f * (2.0f * limit) / 360.0f;
        } else {
            angle = 3.1415927f * (2.0f * limit) / 360.0f;
        }
    }
    return angle;
}

void func_0024D6B0(void *rotation, f32 *direction, Character *character, s16 kind, f32 limit)
{
    f32 pitch = get_pitch(direction);
    f32 yaw = 3.1415927f * character->yaw / 32768.0f;

    if (!character->opponent->is_free && !character->is_free) {
        switch (kind) {
        case 0:
            if (character->number == 27 || character->number == 38 || character->motion == 12 ||
                character->motion == 78)
                pitch = limit_angle(pitch, 15.0f);
            else
                pitch = 0.0f;
            break;
        case 4:
        case 3:
            pitch = limit_angle(pitch, limit);
            break;
        case 10:
        case 9:
            pitch = limit_angle(pitch, 5.0f);
            break;
        case 6:
            if (character->motion == 18)
                pitch = limit_angle(pitch, 5.0f);
            break;
        case 1:
            if (character->opponent->fall > 0.0f) {
                pitch = limit_angle(pitch, limit);
            } else {
                if (character->motion == 72 || character->motion == 39 || character->motion == 29 ||
                    character->motion == 30 || character->motion == 37 || character->motion == 41 ||
                    character->motion == 76 || character->motion == 84)
                    pitch = limit_angle(pitch, 10.0f);
                else
                    pitch = limit_angle(pitch, 5.0f);
            }
            break;
        default:
            pitch = 0.0f;
            break;
        }
    } else {
        if (character->motion == 94 || character->motion == 95)
            limit = 40.0f;
        pitch = limit_angle(pitch, limit);
    }
    motion_float_angles_to_quaternion(rotation, pitch, yaw, 0.0f);
}
