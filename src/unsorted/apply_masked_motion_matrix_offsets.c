#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Rig { u8 unknown_000[0x40]; f32 offset[4]; u8 unknown_050[0x1754]; s32 angle; } Rig;
typedef struct Pose { u8 unknown_000[0x408]; f32 (*matrices)[16]; } Pose;
typedef struct Constraint {
    f32 positions[22][4];
    u8 unknown_160[0x3D8];
    Pose *pose;
    s16 *bones;
    u8 unknown_540[0x28];
    Rig *rig;
} Constraint;
extern void rotate_loaded_vu_matrix_about_y(s32);
extern void save_vu_matrix_and_load_optional(const void *);
static inline s32 is_empty(s32 mask) { return !mask; }
void apply_masked_motion_matrix_offsets(Constraint *constraint, s32 mask)
{
    Rig *rig = constraint->rig;
    Pose *pose = constraint->pose;
    s16 *bones = constraint->bones;
    s32 i;

    save_vu_matrix_and_load_optional(0);
    for (i = 0; !is_empty(mask) && i < 22; i++, mask >>= 1) {
        if (mask & 1) {
            vu_load_transform(pose->matrices[bones[i]]);
            rotate_loaded_vu_matrix_about_y(rig->angle);
            vu_store_position(constraint->positions[i]);
            vu_add(constraint->positions[i], constraint->positions[i], rig->offset);
        }
    }
    vu_restore_transform();
}
