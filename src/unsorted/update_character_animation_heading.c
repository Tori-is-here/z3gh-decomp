#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Motion {
    u8 unknown_00[8];
    u8 *bones[257];
    s32 root;
} Motion;

typedef struct Actor {
    u8 unknown_0000[0x40];
    Vector position;
    u8 unknown_0050[0x30];
    Vector target;
    u8 unknown_0090[0xAF8];
    Motion *motion;
    u8 unknown_0B8C[0x110];
    f32 rate;
    u8 unknown_0CA0[0xC];
    s16 state;
    u8 unknown_0CAE[0x6A6];
    struct Actor *partner;
    u8 unknown_1358[0x44C];
    s32 heading;
    u8 unknown_17A8[4];
    s32 difference;
} Actor;

extern u8 *g_render_data_base;
extern f32 atan2f(f32, f32);
extern void save_vu_matrix_and_load_optional(void *);
extern void initialize_identity_matrix(void *);
extern void func_0013C030(f32);

static inline void subtract_vectors(void *b, void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void rotate_vector(void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddz.xyz vf1, vf30, vf1z
        sqc2 vf1, 0(dst)
    }
}

#define TO_RATIO(angle) ((f32)(((((angle) + 0x7FFF + 1) & 0xFFFF) * 2) - 0x8000 - 0x7FFF) / 65535.0f)
#define TO_RADIANS(angle) (3.1415927f * TO_RATIO(angle))

static inline s32 to_angle(f32 radians)
{
    return 65536.0f * (radians / 6.2831855f);
}

static inline void get_anchor(Actor *actor, Vector *anchor)
{
    switch (actor->state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 11:
    case 13:
    case 14:
    case 20:
        vu_copy(anchor, &actor->position);
        break;
    default:
        vu_copy(anchor, &actor->target);
        break;
    }
}

static inline u8 *get_root(Motion *motion)
{
    return motion->root < 0 ? NULL : motion->bones[motion->root];
}

/* Keeps the order of the operands of a product. */
static inline f32 get_value(f32 value)
{
    return value;
}

void update_character_animation_heading(f32 amount, Actor *actor, s32 keep_position)
{
    Vector moved, offset, difference, from, to;
    s32 is_reversed = 0;
    u8 *root = get_root(actor->motion) + 0x50;
    Actor *partner = actor->partner;
    f32 step;
    s32 angle;
    s32 turn;
    f32 radians;
    if (partner == NULL)
        return;
    if (amount < 0.0f) {
        is_reversed = 1;
        amount = -amount;
    }
    step = *(f32 *)(g_render_data_base + 0x8930) * actor->rate;
    if (step <= 0.0f)
        return;
    {
        f32 difference_1 = amount - 1.0f;
        difference_1 *= difference_1;
        amount *= 1.0f + difference_1 * (step - 1.0f);
    }
    get_anchor(actor, &from);
    get_anchor(partner, &to);
    subtract_vectors(&from, &to, &difference);
    angle = to_angle(atan2f(difference.x, difference.z));
    actor->difference = (angle - actor->heading) & 0xFFFF;
    if (is_reversed)
        angle = (angle + 0x7FFF + 1) & 0xFFFF;
    if (amount <= 0.0f)
        return;
    turn = (angle - actor->heading) & 0xFFFF;
    radians = TO_RADIANS(turn) * get_value(amount) + TO_RADIANS(actor->heading);
    if (!keep_position) {
        save_vu_matrix_and_load_optional(0);
        initialize_identity_matrix(0);
        func_0013C030(TO_RADIANS(actor->heading));
        vu_transform_direction(&offset, root);
        initialize_identity_matrix(0);
        {
            f32 part = TO_RADIANS(turn);
            part *= amount;
            func_0013C030(part);
        }
        rotate_vector(&offset, &moved);
        vu_subtract(&moved, &moved, &offset);
        vu_restore_transform();
        vu_subtract(&actor->position, &actor->position, &moved);
    }
    actor->heading = to_angle(radians);
}
