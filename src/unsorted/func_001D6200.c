#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector4;

typedef struct Matrix {
    Vector4 axes[3];
    Vector4 position;
} Matrix;

typedef struct Bone {
    Matrix matrix;
    Vector4 rotation;
    u8 unknown_50[0x30];
} Bone;

typedef struct Link {
    u8 unknown_00[0x40];
    struct Link *next;
    u8 unknown_44[4];
    s16 index;
    u8 unknown_4A[6];
} Link;

typedef struct Skeleton {
    u8 unknown_00[0x14];
    Link *links;
} Skeleton;

typedef struct Motion {
    u8 unknown_000[4];
    Skeleton *skeleton;
    Bone *bones[0x100];
    Matrix *matrices;
} Motion;

extern void *memcpy(void *, const void *, u32);
extern void select_character_transform_matrix_with_vu_save(Motion *, s32, Matrix *);
extern f32 normalize_vector3_in_place(void *);
extern void save_vu_matrix_and_load_optional(void *);
extern void invert_affine_matrix_or_current_vu_transform(void *);
extern void build_half_angle_quaternion(void *, void *, void *);
extern void multiply_quaternion_xyzw(void *, void *, void *);
extern void apply_quaternion_transform_to_vu_matrix(void *, s32);
extern void func_001423D0(s32 *, s32 *, s32 *, void *);
extern void motion_short_angles_to_quaternion(void *, s32, s32, s32);

static inline void rotate_bone(Bone *bone, Vector4 *rotation)
{
    save_vu_matrix_and_load_optional(bone);
    apply_quaternion_transform_to_vu_matrix(rotation, 0);
    vu_store_transform(bone);
    vu_restore_transform();
}

/* Bends a limb in up to 17 steps so that its end reaches a target. */
void func_001D6200(Motion *motion, s32 index, Vector4 *target, s32 is_kept)
{
    Bone *bone;
    Link *link;
    Bone second_bone;
    s32 iteration;
    s32 x;
    Link *root;
    Bone first_bone;
    s32 step;
    Vector4 total;
    Bone *second;
    Vector4 current;
    Vector4 wanted;
    Vector4 joint;
    Vector4 end;
    Vector4 rotation;
    Vector4 first_rotation;
    Vector4 second_rotation;
    s32 idle;
    s32 has_moved;
    s32 y;
    s32 z;

    root = &motion->skeleton->links[index];
    link = root->next->next;
    vu_clear(&total);
    memcpy(&first_bone, motion->bones[link->next->index], sizeof(Bone));
    memcpy(&second_bone, motion->bones[link->next->next->index], sizeof(Bone));
    link = link->next->next;
    step = 1;
    idle = -1;
    iteration = 0;
    has_moved = 0;
    while (iteration < 17) {
        select_character_transform_matrix_with_vu_save(motion, link->index, &motion->matrices[link->index]);
        select_character_transform_matrix_with_vu_save(motion, index, &motion->matrices[index]);
        vu_copy(&joint, &motion->matrices[link->index].position);
        vu_copy(&end, &motion->matrices[index].position);
        vu_subtract(&current, &end, &joint);
        normalize_vector3_in_place(&current);
        vu_subtract(&wanted, target, &joint);
        normalize_vector3_in_place(&wanted);
        save_vu_matrix_and_load_optional(&motion->matrices[link->index]);
        invert_affine_matrix_or_current_vu_transform(0);
        vu_transform_direction(&current, &current);
        vu_transform_direction(&wanted, &wanted);
        vu_restore_transform();
        build_half_angle_quaternion(&rotation, &current, &wanted);
        if (rotation.w < 0.999998f && rotation.w >= 0.6f) {
            bone = motion->bones[link->index];
            if (step == 1)
                multiply_quaternion_xyzw(&total, &total, &rotation);
            multiply_quaternion_xyzw(&bone->rotation, &bone->rotation, &rotation);
            rotate_bone(bone, &rotation);
            has_moved = 1;
        }
        step++;
        link = link->next->next;
        if (step > 1) {
            if (has_moved)
                idle = 0;
            else
                idle++;
            if (!(idle <= 1 ? 1 : 0))
                break;
            step = 0;
            link = root->next->next;
            has_moved = 0;
        }
        iteration++;
    }

    if (is_kept == 0) {
        Bone *saved;

        bone = motion->bones[root->next->next->next->index];
        second = motion->bones[root->next->next->next->next->index];
        memcpy(bone, &first_bone, sizeof(Bone));
        saved = &second_bone;
        memcpy(second, saved, sizeof(Bone));
        func_001423D0(&x, &y, &z, &total);
        motion_short_angles_to_quaternion(&first_rotation, -x, 0, 0);
        motion_short_angles_to_quaternion(&second_rotation, 0, y, z);
        multiply_quaternion_xyzw(&bone->rotation, &bone->rotation, &first_rotation);
        multiply_quaternion_xyzw(&second->rotation, &second->rotation, &second_rotation);
        rotate_bone(bone, &first_rotation);
        rotate_bone(second, &second_rotation);
    }
}
