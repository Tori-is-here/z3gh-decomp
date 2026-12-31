#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Slot { u8 unknown_0000[0x40]; f32 matrix[16]; u8 unknown_0080[0x20C0]; } Slot;
typedef struct Character { u8 unknown_000[0x650]; f32 position[4]; } Character;
typedef struct Battle { u8 unknown_0000[0x8974]; Character *characters[2]; } Battle;
extern Battle *g_render_data_base;
extern Slot D_0051E750[];
extern f32 normalize_vector3_in_place(void *);
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void write_motion_matrix_from_quaternion(f32 *, const f32 *, const f32 *);
void func_002104C0(s32 number, s32 side)
{
    Slot *slot = &D_0051E750[number];
    f32 rotation[4];
    f32 forward[4];
    f32 direction[4];
    f32 position[4];
    Character *self = g_render_data_base->characters[side];
    Character *other = g_render_data_base->characters[1 - side];

    forward[0] = 0.0f;
    forward[1] = 1.0f;
    forward[2] = 0.0f;
    forward[3] = 1.0f;
    vu_subtract(direction, other->position, self->position);
    normalize_vector3_in_place(direction);
    build_half_angle_quaternion(rotation, forward, direction);
    save_vu_matrix_and_load_optional(slot->matrix);
    vu_store_position(position);
    vu_restore_transform();
    write_motion_matrix_from_quaternion(slot->matrix, rotation, position);
}
