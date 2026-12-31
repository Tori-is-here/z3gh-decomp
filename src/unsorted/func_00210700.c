#include "m2c_prelude.h"
#include "vu_inline.h"
#include "vector4.h"
typedef struct Slot { u8 unknown_0000[0x40]; f32 matrix[16]; u8 unknown_0080[0x20C0]; } Slot;
typedef struct Part { u8 unknown_00[0x50]; f32 matrix[16]; u8 unknown_90[0x30]; } Part;
typedef struct Position { f32 x, y, z, w; } Position;
extern Slot D_0051E750[];
extern Part D_0053FB50[];
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void write_motion_matrix_from_quaternion(f32 *, const f32 *, const f32 *);
void func_00210700(s32 number, const f32 *direction, s32 kind, s32 flags)
{
    switch (kind) {
    case 0:
    {
        Slot *slot = &D_0051E750[number];
        Position forward = {0.0f, 0.0f, 1.0f, 1.0f};
        Position up = {0.0f, 1.0f, 0.0f, 1.0f};
        f32 rotation[4];
        f32 position[4];

        if (flags & 2)
            build_half_angle_quaternion(rotation, &up.x, direction);
        if (flags & 4)
            build_half_angle_quaternion(rotation, &forward.x, direction);
        save_vu_matrix_and_load_optional(slot->matrix);
        vu_store_position(position);
        vu_restore_transform();
        write_motion_matrix_from_quaternion(slot->matrix, rotation, position);
        break;
    }
    case 1:
    {
        Part *part = &D_0053FB50[number];
        Position forward = {0.0f, 0.0f, 1.0f, 1.0f};
        Position up = {0.0f, 1.0f, 0.0f, 1.0f};
        f32 rotation[4];
        f32 position[4];

        if (flags & 2)
            build_half_angle_quaternion(rotation, &up.x, direction);
        if (flags & 4)
            build_half_angle_quaternion(rotation, &forward.x, direction);
        save_vu_matrix_and_load_optional(part->matrix);
        vu_store_position(position);
        vu_restore_transform();
        write_motion_matrix_from_quaternion(part->matrix, rotation, position);
        break;
    }
    }
}
