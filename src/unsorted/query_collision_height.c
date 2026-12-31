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

typedef struct Actor {
    u8 unknown_000[0x650];
    Vector4 joints[22], previous_joints[22];
} Actor;

typedef struct Contact {
    Actor *actor;
    s32 joint;
    s16 kind;
    f32 height;
} Contact;

typedef struct Query {
    Vector4 position, direction;
    void *source;
    Actor *actor;
    s32 joint;
    s16 kind;
} Query;

typedef struct SceneRecord {
    u8 unknown_00[0xC];
    f32 height;
} SceneRecord;

extern SceneRecord *get_current_collision_scene_record(void);
extern f32 func_002D6A20(f32, f32, Contact *);
extern s32 func_002002E0(s32, Query *, s32 *);
extern Textures *D_004D27C4[];
extern Materials *D_004D27C8[];
extern SceneRow *D_004D27D4[];
extern s32 D_004D27E0[], D_004D27E8[];
extern s32 g_scene_resource_context_clear_target[];
extern Partition *find_collision_partition_leaf(Partition *, f32, f32);

static inline void vu_copy(f32 *in, f32 *out)
{
    asm volatile {
        lqc2 vf1, 0(in)
        sqc2 vf1, 0(out)
    }
}

static inline void vu_subtract(f32 *second, f32 *out, f32 *first)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void vu_cross(f32 *first, f32 *second, f32 *out)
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

static inline s32 has_surface(s32 index, s32 flag)
{
    Material *list = D_004D27C8[0]->items[index];
    s32 count = list->count;
    s32 i;

    for (i = 0; i < count; i++) {
        TextureUse *use = &list->uses[i];

        if (!!(D_004D27C4[0]->items[use->texture]->entries[use->entry]->flags & flag))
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

static inline SceneRow *get_row(void)
{
    s32 row = D_004D27E0[0];

    return &D_004D27D4[0][row];
}

f32 query_collision_height(f32 x, f32 z, Contact *contact)
{
    Vector4 *corners[3];
    Partition *node;
    s32 j;
    s32 solid;
    Vector4 edges[3];
    Vector4 cross[3];
    Triangle *triangle;
    Vector4 point;
    s32 i;
    s32 found;
    Partition *previous, *next;
    s32 backward_steps, forward_steps;
    s32 forward;

    if (contact != NULL)
        contact->height = 1.0f;
    if (D_004D27E8[0] == 0)
        return 0.0f;
    if (g_scene_resource_context_clear_target[0] == 1)
        func_002D6A20(x, z, contact);
    node = find_collision_partition_leaf(get_row()->collision->root, x, z);
    if (node == NULL)
        return 0.0f;
    previous = node;
    next = node;
    forward = 1;
    backward_steps = 0;
    forward_steps = 0;
    while (node != NULL) {
        Face **faces;

        found = 0;
        faces = node->faces;
        for (i = 0; i < node->count; i++) {
            Face *face = faces[i];
            Parts *parts;
            s32 part;
            u8 *model;

            triangle = face->triangle;
            parts = face->parts;
            part = face->slots->items[parts->index].part;
            solid = 0;
            model = get_part_model(parts, part);

            if (part >= 0 && face->model == model) {
                if (triangle->material >= 0 && has_surface(triangle->material, 1))
                    solid = 1;
                if (solid) {
                    Vector4 *vertices = face->vertices->block->items;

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
                        vu_subtract(point.v, edges[j].v, corners[j]->v);
                    vu_cross(edges[0].v, edges[1].v, cross[0].v);
                    vu_cross(edges[1].v, edges[2].v, cross[1].v);
                    vu_cross(edges[2].v, edges[0].v, cross[2].v);
                    if (get_sign(cross[0].position.y) == get_sign(cross[1].position.y) &&
                        get_sign(cross[1].position.y) == get_sign(cross[2].position.y) &&
                        get_sign(cross[2].position.y) == get_sign(cross[0].position.y)) {
                        Query query;
                        Actor *actor;

                        if (contact == NULL)
                            goto end;
                        memset(&query, 0, sizeof(query));
                        vu_copy(point.v, query.position.v);
                        actor = contact->actor;
                        query.position.position.x = actor->joints[contact->joint].position.x;
                        query.position.position.z = actor->joints[contact->joint].position.z;
                        vu_subtract(contact->actor->previous_joints[contact->joint].v, query.direction.v,
                                    contact->actor->joints[contact->joint].v);
                        query.source = face;
                        query.actor = contact->actor;
                        query.joint = contact->joint;
                        query.kind = contact->kind;
                        if (has_surface(triangle->material, 8))
                            contact->height = get_current_collision_scene_record()->height;
                        if (!func_002002E0(triangle->material, &query, NULL))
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
                backward_steps++;
            } else {
                if (next != NULL) {
                    node = next->next;
                    next = node;
                } else if (previous != NULL) {
                    node = previous->previous;
                    previous = node;
                }
                forward = 1;
                forward_steps++;
            }
            if (previous == next ||
                (backward_steps > 2 && forward_steps > 2 && backward_steps == forward_steps)) {
                point.position.y = 0.0f;
                break;
            }
        }
    }
end:
    return point.position.y;
}
