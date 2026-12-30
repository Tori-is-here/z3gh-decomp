#include "m2c_prelude.h"

typedef struct Node { f32 rotation[4]; f32 position[4]; u8 unknown_20[0x20]; struct Node *parent; s32 unknown_44; s16 index; } Node;
typedef struct Skeleton { s32 unknown_00[2]; void *matrices[1]; } Skeleton;
extern void transform_vectors_with_vu_matrix(void *);
extern void apply_quaternion_transform_to_vu_matrix(void *, void *);
inline void transform_character_node_translation_into_vu(void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf31, vf31, vf0w
    }
}
#pragma inline_depth(3)
#pragma auto_inline on
void func_002A3660(Skeleton *skeleton, Node *node)
{
    void *matrix;

    if (node->parent)
        func_002A3660(skeleton, node->parent);
    matrix = skeleton->matrices[node->index];
    transform_character_node_translation_into_vu(node->position);
    if (matrix)
        transform_vectors_with_vu_matrix(matrix);
    else
        apply_quaternion_transform_to_vu_matrix(node->rotation, 0);
}
