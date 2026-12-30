#include "m2c_prelude.h"
#include <stddef.h>
#include "vu_inline.h"

typedef union { u128 aligned; f32 lane[4]; } ChainVector;
typedef struct {
    ChainVector basis[3];
    ChainVector translation;
} ChainMatrix;
typedef struct {
    ChainMatrix matrix;
    ChainVector orientation;
} ChainTransform;
typedef struct ChainEntry ChainEntry;
struct ChainEntry {
    u8 pad00[0x40];
    ChainEntry *next;
    u8 pad44[4];
    s16 index;
    u8 pad4A[6];
};
typedef struct {
    u8 pad00[0x14];
    ChainEntry *entries;
} ChainFactory;
typedef struct {
    u8 pad00[4];
    ChainFactory *factory;
    ChainTransform *records[256];
    u32 matrix_address;
} ChainMotion;

typedef char ChainLayout[(sizeof(ChainEntry) == 0x50 &&
    sizeof(ChainMatrix) == 0x40 && offsetof(ChainMotion, matrix_address) == 0x408 &&
    offsetof(ChainTransform, orientation) == 0x40) ? 1 : -1];

extern f32 normalize_vector3_in_place(f32 *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void invert_affine_matrix_or_current_vu_transform(const void *);
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void multiply_quaternion_xyzw(f32 *, const f32 *, const f32 *);
extern void apply_quaternion_transform_to_vu_matrix(const void *, const void *);
extern void rebuild_motion_chain_matrices(ChainEntry *);
extern void push_vu_register_state(const void *);
extern void pop_vu_register_states(u32);
extern ChainTransform **D_004281B0;
extern const ChainMatrix *D_004281C0;

void apply_motion_chain_point_rotation(ChainMotion *motion, s32 root_index, const ChainVector *point)
{
    ChainVector to_root;
    ChainVector to_point;
    ChainVector node_position;
    ChainVector root_position;
    ChainVector delta;
    ChainEntry *node;
    ChainTransform *record;
    s32 node_index;
    s32 next_index;
    {
        const ChainFactory *factory = motion->factory;
        u32 root_offset = root_index * sizeof(ChainEntry);
        node = ((ChainEntry *)(((u8 *)factory->entries) + root_offset))->next->next;
        vu_copy(&node_position, (void *)(motion->matrix_address + node->index * 0x40u + 0x30));
    }
    vu_copy(&root_position, (void *)(motion->matrix_address + root_index * 0x40u + 0x30));
    {
        ChainVector *direction = &to_root;
        ChainVector *origin = &node_position;
        vu_subtract(direction, &root_position, origin);
    }
    normalize_vector3_in_place(to_root.lane);
    {
        ChainVector *direction = &to_point;
        ChainVector *origin = &node_position;
        vu_subtract(direction, (void *)point, origin);
    }
    normalize_vector3_in_place(to_point.lane);
    save_vu_matrix_and_load_optional((const void *)(motion->matrix_address + node->index * 0x40u));
    invert_affine_matrix_or_current_vu_transform(NULL);
    {
        ChainVector *out = &to_root;
        const ChainVector *in = &to_root;
        asm volatile {
            lqc2 vf1, 0(in)
            vmulax.xyzw ACC, vf28, vf1
            vmadday.xyzw ACC, vf29, vf1
            vmaddz.xyz vf1, vf30, vf1
            sqc2 vf1, 0(out)
        }
    }
    {
        ChainVector *out = &to_point;
        const ChainVector *in = &to_point;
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
    build_half_angle_quaternion(delta.lane, to_root.lane, to_point.lane);
    record = motion->records[node->index];
    multiply_quaternion_xyzw(record->orientation.lane, record->orientation.lane, delta.lane);
    save_vu_matrix_and_load_optional(record);
    apply_quaternion_transform_to_vu_matrix(&delta, NULL);
    vu_store_transform(record);
    vu_restore_transform();
    node_index = node->index;
    D_004281B0 = &motion->records[node_index];
    D_004281C0 = (const ChainMatrix *)(motion->matrix_address + node_index * 0x40u);
    next_index = motion->factory->entries[node_index].next->index;
    push_vu_register_state((const void *)(motion->matrix_address + next_index * 0x40u));
    rebuild_motion_chain_matrices(&motion->factory->entries[node_index]);
    pop_vu_register_states(1);
}
