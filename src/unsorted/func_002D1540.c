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
    Vector position;
    Vector unknown_10;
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

typedef struct Trail {
    Style *style;
    u8 unknown_04[8];
    Vector *position;
    u8 unknown_10[0x10];
    f32 time;
    f32 life;
    u8 unknown_28[0x10];
    s16 flags;
    u8 unknown_3A[4];
    s16 pool;
    s32 count;
    u8 unknown_44[0x18];
    s16 next_node;
} Trail;

typedef struct Curve {
    f32 times[4];
    f32 points[3][4];
    f32 unknown_40[3][4];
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
extern s32 sample_keyframe_curve_points(f32, f32, f32, Vector *, Curve *);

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

/* Adds the current position to a trail and smooths the last three segments with points on a curve. */
s32 func_002D1540(Trail *trail)
{
    Vector points[3][4];
    Curve curve;
    Node *first;
    s32 i;
    Pool *pool;
    Node *tail;
    s32 second_count;
    Node *node;
    s32 third_count;
    s32 count;
    Node *second;
    f32 second_distance;
    Node *head;
    f32 third_distance;
    Node *third;
    f32 distance;
    pool = &g_shared_state_mask_context[trail->pool];
    node = &pool->nodes[trail->next_node];
    tail = &pool->tail;
    head = &pool->head;
    if (trail->flags & 0x8000)
        return 1;
    insert_node(node, head, tail);
    vu_copy(&node->position, trail->position);
    vu_subtract(&node->direction, &node->position, &node->previous->position);
    count_node(trail, node);
    if (trail->count > 3) {
        memset(&curve, 0, sizeof(Curve));
        distance = distance_between_xyz_points(node, node->previous);
        second_distance = distance_between_xyz_points(node->previous, node->previous->previous);
        third_distance =
            distance_between_xyz_points(node->previous->previous, node->previous->previous->previous);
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
                curve.points[0][i] = node->position.x;
                curve.points[1][i] = node->position.y;
                curve.points[2][i] = node->position.z;
                node = node->previous;
            }
        }
        if (trail->count == 4) {
            third_count = sample_keyframe_curve_points(third_distance, 0.0f, 1.0f, points[2], &curve);
            second_count = sample_keyframe_curve_points(second_distance, 1.0f, 1.0f, points[1], &curve);
            count = sample_keyframe_curve_points(distance, 2.0f, 1.0f, points[0], &curve);
        } else {
            third_count = sample_keyframe_curve_points(third_distance, 0.0f, 1.0f, points[2], &curve);
            second_count = sample_keyframe_curve_points(second_distance, 1.0f, 1.0f, points[1], &curve);
            count = sample_keyframe_curve_points(distance, 2.0f, 4.0f, points[0], &curve);
        }
        first = tail->previous;
        second = first->previous;
        third = second->previous;
        {
            s32 i;
            for (i = 0; i < third_count; i++) {
                node = &pool->nodes[trail->next_node];
                insert_node(node, head, third);
                vu_copy(&node->position, &points[2][i]);
                vu_subtract(&node->direction, &node->position, &node->previous->position);
                vu_subtract(&node->next->direction, &node->next->position, &node->position);
                count_node(trail, node);
            }
        }
        {
            s32 i;
            for (i = 0; i < second_count; i++) {
                node = &pool->nodes[trail->next_node];
                insert_node(node, head, second);
                vu_copy(&node->position, &points[1][i]);
                vu_subtract(&node->direction, &node->position, &node->previous->position);
                vu_subtract(&node->next->direction, &node->next->position, &node->position);
                count_node(trail, node);
            }
        }
        {
            s32 i;
            for (i = 0; i < count; i++) {
                node = &pool->nodes[trail->next_node];
                insert_node(node, head, first);
                vu_copy(&node->position, &points[0][i]);
                vu_subtract(&node->direction, &node->position, &node->previous->position);
                vu_subtract(&node->next->direction, &node->next->position, &node->position);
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
