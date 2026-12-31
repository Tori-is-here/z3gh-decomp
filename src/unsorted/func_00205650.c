#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Body { u8 unknown_00[0x10]; f32 position[4]; } Body;
typedef struct Force {
    u8 unknown_00[8];
    u32 flags;
    u8 unknown_0C[0x24];
    f32 center[4];
    f32 strength;
    f32 falloff;
} Force;
extern f32 D_004D346C[];
extern f32 length_xyz(const void *);
extern f32 powf(f32, f32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);
void func_00205650(Body *source, void *force_, Body *target)
{
    Force *force = force_;
    f32 step = D_004D346C[0];
    f32 offset[4];
    f32 center[4];

    vu_copy(center, force->center);
    if (force->flags & 1)
        vu_add(center, center, source->position);
    vu_subtract(offset, target->position, center);
    scale_normalize_xyz_copy_and_return_length(step * (force->strength * (1.0f / powf(length_xyz(offset), force->falloff))), offset, offset);
    vu_add(target->position, target->position, offset);
}
