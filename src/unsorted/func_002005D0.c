#include "m2c_prelude.h"
#include "vector4.h"

typedef struct TextureUse {
    s32 texture, entry;
    s32 unknown_08, unknown_0C;
} TextureUse;

typedef struct Material {
    s32 unknown_00, count;
    TextureUse *uses;
} Material;

typedef struct Materials {
    u8 unknown_00[8];
    Material **items;
} Materials;

typedef struct TextureFlags {
    u32 flags;
} TextureFlags;

typedef struct Texture {
    u8 unknown_00[0xC];
    TextureFlags **entries;
} Texture;

typedef struct Textures {
    u8 unknown_00[8];
    Texture **items;
} Textures;

typedef struct Triangle {
    f32 normal[3];
    f32 distance;
    s32 material;
    s32 corners[3];
} Triangle;

typedef struct Part {
    u8 unknown_00[0xC];
    u8 *model;
} Part;

typedef struct Parts {
    s32 index;
    Part *items;
} Parts;

typedef struct PartSlot {
    s32 part, unknown_04;
} PartSlot;

typedef struct PartSlots {
    s32 unknown_00[2];
    PartSlot items[1];
} PartSlots;

typedef struct VertexBlock {
    u8 unknown_00[0x10];
    Vector4 items[1];
} VertexBlock;

typedef struct VertexSet {
    s32 unknown_00;
    VertexBlock *block;
} VertexSet;

typedef struct Face {
    Triangle *triangle;
    s32 unknown_04;
    VertexSet *vertices;
    s32 unknown_0C;
    u8 *model;
    s32 unknown_14;
    Parts *parts;
    s32 unknown_1C;
    PartSlots *slots;
} Face;

typedef struct Partition {
    u8 unknown_00[0x30];
    s32 count;
    u8 unknown_34[0xC];
    struct Partition *previous, *next;
    s32 unknown_48;
    Face **faces;
} Partition;

typedef struct Collision {
    u8 unknown_00[0xBC];
    Partition *root;
} Collision;

typedef struct SceneRow {
    s32 unknown_00;
    Collision *collision;
    u8 unknown_08[0x1C];
} SceneRow;

extern Textures *D_004D27C4[];
extern Materials *D_004D27C8[];
extern SceneRow *D_004D27D4[];
extern s32 D_004D27E0[], D_004D27E8[];
extern s32 g_scene_resource_context_clear_target[];
extern Partition *find_collision_partition_leaf(Partition *, f32, f32);

static inline void vu_subtract(f32 *out, f32 *first, f32 *second)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void vu_cross(f32 *out, f32 *first, f32 *second)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf1, vf2, vf1
        sqc2 vf1, 0(out)
    }
}

static inline f32 get_dot(Vector4 *point, f32 *normal)
{
    return point->position.x * normal[0] + point->position.y * normal[1] + point->position.z * normal[2];
}

static inline f32 get_sign(f32 value)
{
    return value < 0.0f ? -1.0f : 1.0f;
}

static inline s32 has_flag(u32 flags, u32 flag)
{
    return (flags & flag) ? 0 : 1;
}

static inline s32 is_solid(s32 index)
{
    Material *material = D_004D27C8[0]->items[index];
    s32 i;

    for (i = 0; i < material->count; i++) {
        TextureUse *use = &material->uses[i];

        if (!has_flag(D_004D27C4[0]->items[use->texture]->entries[use->entry]->flags, 4))
            return 1;
    }
    return 0;
}

static inline u8 *get_part_model(Parts *parts, s32 part)
{
    u8 *model = parts->items[part].model;

    if (model == NULL)
        model = parts->items[0].model;
    return model;
}

f32 func_002005D0(f32 x, f32 z)
{
    Vector4 *corners[3];
    Vector4 edges[3];
    Vector4 cross[3];
    Vector4 point;
    s32 i;
    Triangle *triangle;
    s32 solid;
    s32 found;
    Partition *previous, *next;
    s32 forward;
    Partition *node;
    s32 j;

    if (D_004D27E8[0] == 0)
        return 0.0f;
    if (g_scene_resource_context_clear_target[0] == 1)
        return 0.0f;
    node = find_collision_partition_leaf(D_004D27D4[0][D_004D27E0[0]].collision->root, x, z);
    previous = node;
    if (node == NULL)
        return 0.0f;
    next = node;
    forward = 1;
    while (node != NULL) {
        Face **faces;

        found = 0;
        faces = node->faces;
        for (i = 0; i < node->count; i++) {
            Parts *parts;
            s32 part;
            u8 *model;

            triangle = faces[i]->triangle;
            parts = faces[i]->parts;
            part = faces[i]->slots->items[parts->index].part;
            solid = 0;
            model = get_part_model(parts, part);

            if (part >= 0 && faces[i]->model == model) {
                if (triangle->material >= 0 && is_solid(triangle->material))
                    solid = 1;
                if (solid) {
                    Vector4 *vertices = faces[i]->vertices->block->items;

                    corners[0] = &vertices[triangle->corners[0]];
                    corners[1] = &vertices[triangle->corners[1]];
                    corners[2] = &vertices[triangle->corners[2]];
                    point.position.y = -(triangle->normal[0] * x + triangle->normal[2] * z -
                                         get_dot(corners[0], triangle->normal));
                    if (point.position.y != 0.0f)
                        point.position.y /= triangle->normal[1];
                    point.position.x = x;
                    point.position.z = z;
                    point.position.w = 1.0f;
                    for (j = 0; j < 3; j++)
                        vu_subtract(edges[j].v, corners[j]->v, point.v);
                    vu_cross(cross[0].v, edges[0].v, edges[1].v);
                    vu_cross(cross[1].v, edges[1].v, edges[2].v);
                    vu_cross(cross[2].v, edges[2].v, edges[0].v);
                    if (get_sign(cross[0].position.y) == get_sign(cross[1].position.y) &&
                        get_sign(cross[1].position.y) == get_sign(cross[2].position.y) &&
                        get_sign(cross[2].position.y) == get_sign(cross[0].position.y)) {
                        goto end;
                    }
                }
            }
        }
        if (!found) {
            if (forward) {
                if (previous != NULL) {
                    node = previous->previous;
                    previous = node;
                } else if (next != NULL) {
                    node = next->next;
                    next = node;
                }
                forward = 0;
            } else {
                if (next != NULL) {
                    node = next->next;
                    next = node;
                } else if (previous != NULL) {
                    node = previous->previous;
                    previous = node;
                }
                forward = 1;
            }
            if (previous == next) {
                point.position.y = 0.0f;
                break;
            }
        }
    }
end:
    return point.position.y;
}
