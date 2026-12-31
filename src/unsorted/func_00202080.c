#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Sphere {
    Vector center;
    f32 radius, radius_squared;
} Sphere;

typedef struct Shape {
    s32 kind;
    s32 unknown_04;
    void *data;
    s32 floor_material, wall_material;
} Shape;

typedef struct State {
    s32 unknown_00[3];
    s32 group;
} State;

typedef struct Track {
    s32 frame;
    State *states;
} Track;

typedef struct Frame {
    s32 state, unknown_04;
} Frame;

typedef struct Timeline {
    s32 unknown_00[2];
    Frame frames[1];
} Timeline;

typedef struct Floor {
    Shape *shape;
    s32 group, unknown_08;
    Track *track;
    s32 unknown_10;
    Timeline *timeline;
} Floor;

typedef struct Mesh {
    s32 unknown_00;
    void *vertices;
} Mesh;

typedef struct Wall {
    Shape *shape;
    s32 unknown_04;
    Mesh *mesh;
    s32 unknown_0C, group, unknown_14;
    Track *track;
    s32 unknown_1C;
    Timeline *timeline;
} Wall;

typedef struct Area {
    Vector center;
    u8 unknown_10[8];
    f32 height;
    s32 unknown_1C;
    f32 radius_squared;
    s32 first, last;
    s32 floor_count, wall_count;
    u8 unknown_34[0x10];
    struct Area *next;
    Floor **floors;
    Wall **walls;
} Area;

typedef struct Place {
    u8 unknown_00[0xC8];
    Area *areas;
} Place;

typedef struct Row {
    s32 unknown_00;
    Place *place;
    s32 unknown_08[7];
} Row;

typedef struct Hit {
    Vector position, normal;
    s32 kind, event, place, sound;
} Hit;

typedef struct Surface {
    s32 flags;
} Surface;

typedef struct Group {
    u8 unknown_00[0xC];
    Surface **surfaces;
} Group;

typedef struct Material {
    s32 group, surface, unknown_08, unknown_0C;
} Material;

typedef struct MaterialList {
    s32 unknown_00, count;
    Material *materials;
} MaterialList;

typedef struct GroupTable {
    u8 unknown_00[8];
    Group **groups;
} GroupTable;

typedef struct ListTable {
    u8 unknown_00[8];
    MaterialList **lists;
} ListTable;

typedef struct Actor {
    u8 unknown_000[0x650];
    Vector joints[22], previous_joints[22];
} Actor;

typedef struct Contact {
    Actor *actor;
    s32 joint;
    s16 unknown_08;
} Contact;

typedef struct Query {
    Vector position, direction;
    void *source;
    Actor *actor;
    s32 joint;
    s16 unknown_2C;
} Query;

extern GroupTable *D_004D27C4[];
extern ListTable *D_004D27C8[];
extern Row *D_004D27D4[];
extern s32 D_004D27E0[];
extern s32 D_004D27E8[];
extern s32 g_scene_resource_context_clear_target[];
extern Hit *D_004279CC;
extern Hit D_004D2860[64];
extern s32 collision_state_bit_1(void);
extern s32 collision_sphere_bounds_overlap_xz(Sphere *, Sphere *);
extern s32 func_001FF6A0(Vector *, Vector *, Sphere *, void *, Shape *);
extern s32 func_001FFAC0(Vector *, Vector *, Sphere *, Vector *, void *);
extern s32 func_001FFC10(Vector *, Vector *, Sphere *, Vector *, void *);
extern s32 func_001FFE70(Vector *, Vector *, Sphere *, Vector *, void *);

static inline void vu_copy(void *dst, void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_subtract(void *dst, void *a, void *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline s32 has_surface(s32 index, s32 mask)
{
    MaterialList *list = D_004D27C8[0]->lists[index];
    s32 count = list->count;
    s32 i;

    for (i = 0; i < count; i++) {
        Material *material = &list->materials[i];

        if (!!(D_004D27C4[0]->groups[material->group]->surfaces[material->surface]->flags & mask))
            return 1;
    }
    return 0;
}

static inline s32 hit_floor(Shape *shape, Hit *hit, Sphere *sphere, Vector *direction)
{
    s32 result = 0;

    switch (shape->kind) {
    case 0:
        result = func_001FFE70(&hit->position, &hit->normal, sphere, direction, shape->data);
        break;
    case 1:
        result = func_001FFC10(&hit->position, &hit->normal, sphere, direction, shape->data);
        break;
    case 2:
        result = func_001FFAC0(&hit->position, &hit->normal, sphere, direction, shape->data);
        break;
    }
    return result;
}

static inline void copy_position(Hit *hit, Query *query)
{
    asm volatile {
        lqc2 vf1, 0(hit)
        sqc2 vf1, 0(query)
    }
}

s32 func_00202080(Sphere *sphere, Vector *direction, Contact *contact)
{
    Sphere bound;
    Area *area;
    s32 count, i, result;

    if (D_004D27E8[0] == 0)
        return 0;
    if (g_scene_resource_context_clear_target[0] == 1)
        return 0;
    area = D_004D27D4[0][D_004D27E0[0]].place->areas;
    count = 0;
    memset(D_004279CC, 0, sizeof(D_004D2860));
    while (area != NULL) {
        Floor **floors;
        Wall **walls;

        vu_copy(&bound.center, &area->center);
        bound.radius_squared = area->radius_squared;
        if (area->first != area->last) {
            f32 half = area->height / 4.0f;

            bound.center.z = area->center.z + half;
            if (collision_sphere_bounds_overlap_xz(&bound, sphere))
                goto check;
            bound.center.z = area->center.z - half;
            if (collision_sphere_bounds_overlap_xz(&bound, sphere))
                goto check;
        } else {
            if (collision_sphere_bounds_overlap_xz(&bound, sphere))
                goto check;
        }
        area = area->next;
        continue;
    check:
        floors = area->floors;
        for (i = 0; i < area->floor_count; i++) {
            Floor *floor = floors[i];
            Track *track = floor->track;
            s32 state = floor->timeline->frames[track->frame].state;
            State *states = track->states;
            s32 group = states[state].group;

            if (group == 0)
                group = states->group;
            if (state >= 0 && floor->group == group) {
                Shape *shape = floor->shape;

                if (shape->floor_material < 0 || has_surface(shape->floor_material, 1)) {
                    if (hit_floor(shape, &D_004D2860[count], sphere, direction)) {
                        if (shape->floor_material >= 0 && collision_state_bit_1()) {
                            Query query;

                            memset(&query, 0, sizeof(query));
                            copy_position(&D_004D2860[count], &query);
                            vu_copy(&query.direction, direction);
                            if (contact != NULL) {
                                Actor *actor = contact->actor;

                                vu_subtract(&query.direction, &actor->joints[contact->joint],
                                            &actor->previous_joints[contact->joint]);
                                query.source = floor;
                                query.actor = contact->actor;
                                query.joint = contact->joint;
                                query.unknown_2C = contact->unknown_08;
                            } else {
                                query.source = floor;
                                query.joint = 0;
                                query.unknown_2C = -1;
                            }
                        }
                        count++;
                    }
                }
            }
        }
        walls = area->walls;
        for (i = 0; i < area->wall_count; i++) {
            Wall *wall = walls[i];
            Track *track = wall->track;
            s32 state = wall->timeline->frames[track->frame].state;
            State *states = track->states;
            s32 group = states[state].group;

            if (group == 0)
                group = states->group;
            if (state >= 0 && wall->group == group) {
                Shape *shape = wall->shape;
                void *vertices = wall->mesh->vertices;
                Hit *hit;

                if (shape->wall_material < 0 || has_surface(shape->wall_material, 1)) {
                    hit = &D_004D2860[count];
                    result = func_001FF6A0(&hit->position, &hit->normal, sphere, vertices, shape);
                    if (result) {
                        hit->kind = result;
                        if (shape->wall_material >= 0 && collision_state_bit_1()) {
                            Query query;

                            memset(&query, 0, sizeof(query));
                            vu_copy(&query.position, &hit->position);
                            vu_copy(&query.direction, direction);
                            if (contact != NULL) {
                                Actor *actor = contact->actor;

                                vu_subtract(&query.direction, &actor->joints[contact->joint],
                                            &actor->previous_joints[contact->joint]);
                                query.source = wall;
                                query.actor = contact->actor;
                                query.joint = contact->joint;
                                query.unknown_2C = contact->unknown_08;
                            } else {
                                query.source = wall;
                                query.joint = 0;
                                query.unknown_2C = -1;
                            }
                        }
                        count++;
                    }
                }
            }
        }
        area = area->next;
    }
    return count;
}
