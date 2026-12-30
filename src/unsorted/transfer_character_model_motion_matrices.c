#include "m2c_prelude.h"

typedef struct { u128 rows[4]; } Matrix;
typedef struct { f32 x, y, z, w; } Vector;
typedef struct Motion { Matrix matrix; Vector vectors[4]; } Motion;
typedef struct Model { u8 unknown_000[0x45C]; Motion *motions; } Model;
typedef struct Binding { s16 joints[9]; u8 unknown_12[0xA]; Model *model; } Binding;
typedef struct Holder { u8 unknown_00[0x30]; Binding binding; } Holder;
void transfer_character_model_motion_matrices(Binding *binding, Holder *holder, s32 reverse)
{
    Model *from;
    Model *to;
    s16 *from_joints;
    s16 *to_joints;
    Motion *from_motions;
    Motion *to_motions;
    s32 i;

    if (binding == 0)
        return;
    if (holder == 0)
        return;
    if (reverse == 0) {
        from = binding->model;
        from_joints = binding->joints;
        to = holder->binding.model;
        to_joints = holder->binding.joints;
    } else {
        from = holder->binding.model;
        from_joints = holder->binding.joints;
        to = binding->model;
        to_joints = binding->joints;
    }
    from_motions = from->motions;
    to_motions = to->motions;
    for (i = 0; i < 9; i++) {
        s32 a = from_joints[i];
        if (a >= 0) {
            s32 b = to_joints[i];
            if (b >= 0) {
                Motion *source = &from_motions[a];
                Motion *target = &to_motions[b];

                target->matrix = source->matrix;
                target->vectors[0] = source->vectors[0];
                target->vectors[1] = source->vectors[1];
                target->vectors[2] = source->vectors[2];
                target->vectors[3] = source->vectors[3];
            }
        }
    }
}
