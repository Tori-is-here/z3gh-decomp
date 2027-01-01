#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector;

typedef struct Node Node;

struct Node {
    Vector start;
    Vector end;
    Vector direction;
    f32 life;
    Node *next;
    Node *previous;
    s32 index;
};

typedef struct Pool {
    Node nodes[60];
    Node head;
    Node tail;
} Pool;

typedef struct Style {
    u8 unknown_00[0x5C];
    s32 length;
} Style;

typedef struct Character {
    u8 unknown_0000[0xB9C];
    s32 number;
    u8 unknown_0BA0[0x115C];
    s32 effect;
} Character;

typedef struct Trail {
    Style *style;
    u8 unknown_04[8];
    Vector *start;
    Vector *end;
    Character *character;
    u8 unknown_18[8];
    f32 time;
    f32 life;
    u8 unknown_28[0x10];
    s16 flags;
    u8 unknown_3A[4];
    s16 pool;
    s32 count;
    u8 unknown_44[0x18];
    s16 next_node;
    s16 joint;
} Trail;

typedef struct Curve {
    f32 times[4];
    f32 start[3][4];
    f32 end[3][4];
} Curve;

typedef struct Render {
    u8 unknown_0000[0x8930];
    f32 speed;
} Render;

extern Pool *g_shared_state_mask_context;
extern Render *g_render_data_base;
extern s8 D_00428074;
extern void *memset(void *, s32, u32);
extern f32 distance_between_xyz_points(void *, void *);
extern s32 sample_dual_keyframe_curve_points(f32, f32, f32, Vector *, Vector *, Curve *);
extern void transform_atr_effect_reference_vector(Vector *, const Vector *, Character *, s32);
extern const Vector D_0040F640;
extern const Vector D_0040F650;
extern const Vector D_0040F660;
extern const Vector D_0040F670;
extern const Vector D_0040F680;
extern const Vector D_0040F690;

static inline f32 get_speed(void)
{
    if (g_render_data_base != 0)
        return g_render_data_base->speed;
    return D_00428074 != 3 ? 1.0f : 1.2f;
}

static inline void insert_node(Node *node, Node *head, Node *next)
{
    if (node->next != 0 && node == head->next) {
        head->next->next->previous = head;
        head->next = head->next->next;
    }
    memset(node, 0, sizeof(Node));
    node->next = next;
    node->previous = next->previous;
    next->previous = node;
    node->previous->next = node;
}

static inline void count_node(Trail *trail, Node *node)
{
    Node *head = &g_shared_state_mask_context[trail->pool].head;
    Style *style = trail->style;
    node->life = trail->life;
    node->index = trail->next_node;
    trail->next_node++;
    trail->count++;
    if (trail->count >= style->length) {
        trail->count = style->length;
        trail->next_node = head->next->index;
    }
    if (trail->count >= 60) {
        trail->count = 60;
        trail->next_node = head->next->index;
    }
}

#pragma opt_lifetimes off

/* Adds the current edge to a ribbon and smooths the last three segments with points on two curves. */
s32 func_002CF750(Trail *trail)
{
    f32 second_distance;
    Node *tail;
    f32 third_distance;
    s32 third_count;
    Pool *pool;
    s32 second_count;
    Node *first;
    f32 distance;
    s32 i;
    Node *third;
    Node *node;
    Node *head;
    Vector position;
    Vector starts[3][4];
    Vector ends[3][4];
    s32 count;
    Curve curve;
    Node *second;
    pool = &g_shared_state_mask_context[trail->pool];
    tail = &pool->tail;
    head = &pool->head;
    node = &pool->nodes[trail->next_node];
    if (trail->flags & 0x8000)
        return 1;
    insert_node(node, head, tail);
    if (trail->character->number == 0x25) {
        transform_atr_effect_reference_vector(&position, &D_0040F640, trail->character, trail->joint);
        vu_copy(&node->start, &position);
        transform_atr_effect_reference_vector(&position, &D_0040F650, trail->character, trail->joint);
        vu_copy(&node->end, &position);
    } else if (trail->character->number == 8) {
        transform_atr_effect_reference_vector(&position, &D_0040F660, trail->character, trail->joint);
        vu_copy(&node->start, &position);
        transform_atr_effect_reference_vector(&position, &D_0040F670, trail->character, trail->joint);
        vu_copy(&node->end, &position);
    } else if (trail->character->effect == 0x26) {
        transform_atr_effect_reference_vector(&position, &D_0040F680, trail->character, trail->joint);
        vu_copy(&node->start, &position);
        transform_atr_effect_reference_vector(&position, &D_0040F690, trail->character, trail->joint);
        vu_copy(&node->end, &position);
    } else if (trail->character->number == 1) {
        vu_copy(&node->start, trail->start);
        vu_copy(&node->end, trail->end);
    }
    vu_subtract(&node->direction, &node->start, &node->previous->start);
    count_node(trail, node);
    if (trail->count > 3) {
        memset(&curve, 0, sizeof(Curve));
        distance = distance_between_xyz_points(&node->end, &node->previous->end);
        second_distance = distance_between_xyz_points(&node->previous->end, &node->previous->previous->end);
        third_distance = distance_between_xyz_points(&node->previous->previous->end,
                                                     &node->previous->previous->previous->end);
        if (trail->count == 4) {
            curve.times[0] = 0.0f;
            curve.times[1] = 1.0f;
            curve.times[2] = 2.0f;
            curve.times[3] = 3.0f;
        } else {
            curve.times[0] = 0.0f;
            curve.times[1] = 1.0f;
            curve.times[2] = 2.0f;
            curve.times[3] = 6.0f;
        }
        {
            s32 i;
            for (i = 3; i >= 0; i--) {
                curve.start[0][i] = node->start.x;
                curve.start[1][i] = node->start.y;
                curve.start[2][i] = node->start.z;
                curve.end[0][i] = node->end.x;
                curve.end[1][i] = node->end.y;
                curve.end[2][i] = node->end.z;
                node = node->previous;
            }
        }
        if (trail->count == 4) {
            third_count =
                sample_dual_keyframe_curve_points(third_distance, 0.0f, 1.0f, starts[2], ends[2], &curve);
            second_count =
                sample_dual_keyframe_curve_points(second_distance, 1.0f, 1.0f, starts[1], ends[1], &curve);
            count = sample_dual_keyframe_curve_points(distance, 2.0f, 1.0f, starts[0], ends[0], &curve);
        } else {
            third_count =
                sample_dual_keyframe_curve_points(third_distance, 0.0f, 1.0f, starts[2], ends[2], &curve);
            second_count =
                sample_dual_keyframe_curve_points(second_distance, 1.0f, 1.0f, starts[1], ends[1], &curve);
            count = sample_dual_keyframe_curve_points(distance, 2.0f, 4.0f, starts[0], ends[0], &curve);
        }
        first = tail->previous;
        second = first->previous;
        third = second->previous;
        {
            s32 i;
            for (i = 0; i < third_count; i++) {
                node = &pool->nodes[trail->next_node];
                insert_node(node, head, third);
                vu_copy(&node->start, &starts[2][i]);
                vu_copy(&node->end, &ends[2][i]);
                count_node(trail, node);
            }
        }
        {
            s32 i;
            for (i = 0; i < second_count; i++) {
                node = &pool->nodes[trail->next_node];
                insert_node(node, head, second);
                vu_copy(&node->start, &starts[1][i]);
                vu_copy(&node->end, &ends[1][i]);
                count_node(trail, node);
            }
        }
        {
            s32 i;
            for (i = 0; i < count; i++) {
                node = &pool->nodes[trail->next_node];
                insert_node(node, head, first);
                vu_copy(&node->start, &starts[0][i]);
                vu_copy(&node->end, &ends[0][i]);
                count_node(trail, node);
            }
        }
    }
    trail->time -= get_speed();
    if (trail->time < 0.0f) {
        trail->time = 0.0f;
        trail->flags |= 0x8000;
    }
    return 0;
}
