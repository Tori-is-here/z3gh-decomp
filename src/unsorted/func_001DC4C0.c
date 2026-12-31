#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Shape {
    u8 unknown_00[4];
    u16 flags;
    u8 unknown_06[2];
    u8 radius;
} Shape;

typedef struct Attack {
    u8 unknown_00[4];
    Shape shape;
} Attack;

typedef struct Node Node;

struct Node {
    Vector start;
    Vector end;
    Attack *attack;
    u8 unknown_24[8];
    Node *next;
};

typedef struct Body {
    u8 unknown_000[0x1A0];
    Node *nodes;
    u8 unknown_1A4[6];
    s8 is_held;
} Body;

typedef struct Character Character;

struct Character {
    u8 unknown_0000[0x130];
    Vector contact;
    u8 unknown_0140[0x7E0];
    Body body;
    u8 unknown_0ACC[0xE8];
    f32 *scale;
    u8 unknown_0BB8[0x79C];
    Character *opponent;
    u8 unknown_1358[0x454];
    s32 angle;
    u8 unknown_17B0[0x854];
    s8 is_wide;
    u8 unknown_2005[2];
    s8 has_contact;
};

typedef struct RenderData {
    u8 unknown_0000[0x8938];
    s32 mode;
} RenderData;

extern RenderData *g_render_data_base;
extern void scale_vector4(void *, const void *, f32);
extern f32 squared_distance_between_xyz_points(void *, void *);

static inline void vu_blend(void *dst, void *a, void *b, f32 ratio)
{
    u32 bits;

    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        mfc1 bits, ratio
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(dst)
    }
}

static inline s32 is_sideways(Character *character)
{
    f32 angle = 360.0f * ((f32)character->angle / 65536.0f);

    if (angle > 90.0f && angle < 270.0f)
        return 1;
    return 0;
}

static inline void add_step(void *a, void *b, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

/* Finds where one of the character's attacks touches the opponent. */
s32 func_001DC4C0(Character *character)
{
    Body *body = &character->opponent->body;
    Node *node = character->body.nodes;
    Node *other;
    Vector point;
    Vector step;
    s32 is_found;
    s32 i;
    f32 radius;

    if (node == 0 || body->nodes == 0)
        return 0;
    if (is_sideways(character))
        return 0;
    while (node != 0) {
        Shape *shape = &node->attack->shape;

        if (!(shape->flags & 4)) {
            node = node->next;
            continue;
        }
        if (shape->radius != 0)
            radius = 0.1f * (f32)(u32)shape->radius;
        else
            radius = 2.0f;
        radius *= *character->scale;
        vu_subtract(&step, &node->start, &node->end);
        scale_vector4(&step, &step, 0.5f);
        add_step(&node->end, &step, &point);
        is_found = 0;
        for (i = 0; i < 2; i++) {
            other = body->nodes;
            while (other != 0) {
                Shape *target = &other->attack->shape;
                f32 reach;
                f32 total;
                f32 distance;

                if (target->flags & 0x10A) {
                    other = other->next;
                    continue;
                }
                if (target->radius != 0)
                    reach = 0.1f * (f32)(u32)target->radius;
                else
                    reach = 2.0f;
                reach *= *character->opponent->scale;
                distance = squared_distance_between_xyz_points(other, &point);
                total = radius + reach;
                if (distance <= total * total) {
                    vu_blend(&character->contact, other, &point, 0.5f);
                    if (body->is_held > 0 && g_render_data_base->mode == 4)
                        return 1;
                    is_found = 1;
                    character->has_contact = 1;
                    break;
                }
                if (character->is_wide) {
                    is_found = 1;
                    character->has_contact = 1;
                    break;
                }
                other = other->next;
            }
            if (is_found)
                break;
            add_step(&point, &step, &point);
        }
        node = node->next;
    }
    return 0;
}
