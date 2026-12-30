#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vu_inline.h"
typedef union { u128 align; f32 v[4]; u32 words[4]; } Vector;
typedef struct { Vector position,direction,original_direction; u8 *owner; const Vector *source; u8 pad38[8]; OrderedResourceRecord *record; u8 pad44[0x12]; s16 resource; } ResourceNode;
typedef struct { u8 pad00[8]; s32 base_index; u8 pad0C[8]; } ResourceTable;
extern s32 func_00248190(s32);
extern f32 normalize_xyz_copy_and_return_length(f32 *,const f32 *);
extern void build_half_angle_quaternion(f32 *,const f32 *,const f32 *);
extern void func_0020BF40(void *,s32);
extern u8 *g_async_read_runtime_config_pointer_00427A00;
void func_0021CAE0(ResourceNode *node)
{
    Vector result;
    Vector reference;
    Vector normal;
    u8 *owner = node->owner;
    const Vector *source = node->source;
    ResourceTable *table;
    s32 index;
    s32 base_index;
    s32 side;
    u32 flags;
    OrderedResourceDescriptorRoot *descriptor;
    *((s32 *)(g_async_read_runtime_config_pointer_00427A00 + 0x68)) &= ~4;
    {
        Vector *dest = &node->position;
        vu_copy(dest, (void *)source);
    }
    {
        Vector *dest = &node->direction;
        const Vector *src = source + 1;
        vu_copy(dest, (void *)src);
    }
    {
        Vector *dest = &node->original_direction;
        const Vector *src = &node->direction;
        vu_copy(dest, (void *)src);
    }
    side = *((s32 *)(owner + 0x1350));
    index = node->resource;
    table = (ResourceTable *)func_00248190(side);
    base_index = table->base_index;
    side = *((s32 *)(owner + 0x1350));
    descriptor = ((OrderedResourceDescriptorRoot **)(((u8 *)table) + 0x14))[base_index + index];
    if (side)
        flags = 0x04000020u;
    else
        flags = 0x04000010u;
    node->record = create_ordered_resource_record_with_children(descriptor, flags, 0);
    if (node->record) {
        reference.v[1] = 1.0f;
        reference.v[3] = 1.0f;
        reference.v[0] = 0.0f;
        reference.v[2] = 0.0f;
        normalize_xyz_copy_and_return_length(normal.v, node->direction.v);
        {
            f32 *p = normal.v;
            vu_negate(p, p);
        }
        build_half_angle_quaternion(result.v, reference.v, normal.v);
        func_0020BF40(node->record, (s32)result.v);
    }
}
