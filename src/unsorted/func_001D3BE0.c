#include "m2c_prelude.h"
#include <stddef.h>

typedef union {
    u128 aligned;
    f32 value[4];
} RigConstraintVector;

typedef struct {
    RigConstraintVector position;
    s32 padding[4];
} RigPointSetting;

typedef struct {
    u8 pad00[0x1E];
    s16 count;
    u8 pad20[0x60];
    RigPointSetting point[];
} RigConstraints;

typedef struct {
    u8 pad00[0x10];
    RigConstraintVector mapped_points[8];
} RigConstraintDriver;

typedef struct {
    u8 pad00[0x50];
    RigConstraintVector previous_position;
} RigConstraintNode;

typedef struct {
    RigConstraintVector current_position;
    RigConstraintVector desired_position;
} RigBasisPositions;

extern RigConstraintDriver *D_00428184;
extern RigConstraints *D_00428188;
extern RigConstraintNode *D_0042818C;
extern RigBasisPositions *D_004281A8;
extern void *D_004279A0;
extern u128 D_00403010[];
extern f32 normalize_vector3_in_place(f32 *);
extern f32 dot_product_xyz(f32 *, f32 *);
extern void scale_vector4(f32, f32 *, f32 *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, f32 *, f32 *);
extern void save_vu_matrix_and_load_optional(void *);
extern void invert_affine_matrix_or_current_vu_transform(void *);
extern void build_half_angle_quaternion(f32 *, f32 *, f32 *);
extern void func_001D3F40(void *, void *);

static inline void *holdp(void *value)
{
    return value;
}

void func_001D3BE0(void)
{
    RigConstraintNode *node;
    RigConstraintVector sample;
    RigBasisPositions *basis;
    RigConstraints *settings;
    RigConstraintVector unit_direction;
    void *original_matrix;
    RigConstraintDriver *driver = D_00428184;
    RigConstraintVector desired_delta;
    RigConstraintVector world_delta;
    RigConstraintVector limited;
    RigConstraintVector quaternion;
    s32 index;
    settings = D_00428188;
    node = D_0042818C;
    basis = D_004281A8;
    original_matrix = D_004279A0;
    {
        *(&sample.aligned) = *D_00403010;
    }
    if (settings->count == 0)
        return;
    index = 0;
    for (; index < settings->count; ++index) {
        RigPointSetting *point = holdp(((index * 0x20) + ((u8 *)settings)) + 0x80);
        f32 radius;
        f32 length;
        {
            RigConstraintVector *output = &sample;
            RigConstraintVector *input = holdp(((index * 0x10) + ((u8 *)driver)) + 0x10);
            asm volatile {
                lqc2 vf1, 0(input)
                sqc2 vf1, 0(output)
            }
        }
        {
            RigConstraintVector *output = &unit_direction;
            RigConstraintVector *input = &sample;
            RigConstraintVector *other = &basis->desired_position;
            asm volatile {
                lqc2 vf1, 0(other)
                lqc2 vf2, 0(input)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(output)
            }
        }
        radius = point->position.value[3];
        length = normalize_vector3_in_place(unit_direction.value);
        if (!(radius <= length)) {
            {
                RigConstraintVector *delta = &desired_delta;
                RigConstraintVector *previous = &node->previous_position;
                RigConstraintVector *desired = &basis->desired_position;
                asm volatile {
                    lqc2 vf1, 0(desired)
                    lqc2 vf2, 0(previous)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(delta)
                }
            }
            {
                RigConstraintVector *nearest = &sample;
                RigConstraintVector *delta = &world_delta;
                asm volatile {
                    lqc2 vf1, 0(basis)
                    lqc2 vf2, 0(nearest)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(delta)
                }
            }
            if (!(dot_product_xyz(unit_direction.value, world_delta.value) <= 0.0f)) {
                RigConstraintVector *output;
                RigConstraintVector *left;
                RigConstraintVector *right;
                scale_vector4(radius - length, unit_direction.value, unit_direction.value);
                output = &limited;
                left = &desired_delta;
                right = &unit_direction;
                asm {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(output)
                }

            } else {
                RigConstraintVector *output;
                RigConstraintVector *right;
                RigConstraintVector *left;
                scale_normalize_xyz_copy_and_return_length(radius, world_delta.value, world_delta.value);
                output = &limited;
                left = &sample;
                right = &world_delta;
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(output)
                }

                {
                    RigConstraintVector *inout = &limited;
                    RigConstraintVector *previous = &node->previous_position;
                    asm volatile {
                        lqc2 vf1, 0(inout)
                        lqc2 vf2, 0(previous)
                        vsub.xyz vf1, vf1, vf2
                        sqc2 vf1, 0(inout)
                    }
                }
            }
            save_vu_matrix_and_load_optional(original_matrix);
            invert_affine_matrix_or_current_vu_transform(NULL);
            {
                RigConstraintVector *out = &desired_delta;
                RigConstraintVector *in = &desired_delta;
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw ACC, vf28, vf1
                    vmadday.xyzw ACC, vf29, vf1
                    vmaddz.xyz vf1, vf30, vf1
                    sqc2 vf1, 0(out)
                }
            }
            {
                RigConstraintVector *out = &limited;
                RigConstraintVector *in = &limited;
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw ACC, vf28, vf1
                    vmadday.xyzw ACC, vf29, vf1
                    vmaddz.xyz vf1, vf30, vf1
                    sqc2 vf1, 0(out)
                    vmove.xyzw vf28, vf24
                    vmove.xyzw vf29, vf25
                    vmove.xyzw vf30, vf26
                    vmove.xyzw vf31, vf27
                }
            }
            normalize_vector3_in_place(desired_delta.value);
            normalize_vector3_in_place(limited.value);
            build_half_angle_quaternion(quaternion.value, desired_delta.value, limited.value);
            func_001D3F40(NULL, &quaternion);
        }
    }
}
