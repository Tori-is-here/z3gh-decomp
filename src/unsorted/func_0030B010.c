#include "m2c_prelude.h"

typedef struct Node {
    u8 unknown_00[0x30];
    f32 position[4];
} Node;

typedef struct Board {
    u8 unknown_00[0x44];
    Node *node;
    u8 unknown_48[8];
    f32 speed;
} Board;

typedef struct Point {
    f32 x, y, z, w;
} Point __attribute__((aligned(16)));

typedef struct Vector3 {
    f32 x, y, z;
} Vector3;

typedef struct Path {
    Vector3 position, target;
    f32 rate;
} Path;

typedef struct Walker {
    u8 unknown_00[0x30];
    Path path;
} Walker;

extern u16 D_0058664C[][0x5C], D_005866AC[][0x5C];
extern u16 D_00586704[], D_00586764[];
extern s8 D_0057E940[], D_0046A5D6[];
extern f32 normalize_vector3_in_place(void *);
extern void scale_vector4(f32, void *, const void *);
extern void func_00307B40(void);
extern f32 length_xyz(const void *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);
extern Board *D_00428554;
extern s8 D_00584B92[];

static inline void get_place(s32 rounds, s32 round, s32 index, f32 *x, f32 *y)
{
    f32 left = ((1 << rounds) - 1) * 100 + 400 + rounds * 5;
    f32 top = 50.0f + (f32)((rounds + 1) * 100 + 136);
    s32 i;

    left /= -2.0f;
    top /= 2.0f;
    if (y)
        *y = top - 64.0f - 50.0f - (f32)(round * 100);
    for (i = 1; i <= round; i++)
        left += 0.5f * (f32)((1 << (i - 1)) * 100);
    if (x)
        *x = 200.0f + left + (f32)(index * 100);
}

/* Static in the original: func_0030BDB0 and func_0030BFB0 rely on the registers that it leaves alone. */
static s32 func_0030B010(s32 side)
{
    f32 *position = D_00428554->node->position;
    s32 rounds = D_00584B92[0];
    f32 x;
    f32 y;

    switch (side) {
    case 0:
        get_place(rounds, 0, 0, &x, &y);
        if (position[0] <= x) {
            position[0] = x;
            return 0;
        }
        return 1;
    case 1:
        get_place(rounds, rounds, 0, &x, &y);
        if (position[1] <= y) {
            position[1] = y;
            return 0;
        }
        return 1;
    case 2:
        get_place(rounds, 0, (1 << rounds) - 1, &x, &y);
        if (position[0] < x)
            return 1;
        position[0] = x;
        return 0;
    case 3:
        get_place(rounds, 0, 0, &x, &y);
        if (position[1] < y - 100.0f)
            return 1;
        position[1] = y - 100.0f;
        return 0;
    }
    return 0;
}

static inline void move_board(f32 x, f32 y, f32 z)
{
    f32 *position = D_00428554->node->position;
    s32 i;

    position[0] += x;
    position[1] += y;
    position[2] += z;
    for (i = 0; i < 4; i++)
        func_0030B010(i);
}

void func_0030BDB0(void)
{
    Point step = {0.0f, 0.0f, 0.0f, 1.0f};
    s32 held;

    if (D_0057E940[0] == 1) {
        s32 player = D_0046A5D6[0];

        held = D_0058664C[player][0] | D_005866AC[player][0];
        if (held & 0x80)
            step.x = -1.0f;
        if (held & 0x20)
            step.x = 1.0f;
        if (held & 0x10)
            step.y = -1.0f;
        if (held & 0x40)
            step.y = 1.0f;
    } else {
        held = D_0058664C[0][0] | D_005866AC[0][0] | (D_00586704[0] | D_00586764[0]);
        if (held & 0x80)
            step.x = -1.0f;
        if (held & 0x20)
            step.x = 1.0f;
        if (held & 0x10)
            step.y = -1.0f;
        if (held & 0x40)
            step.y = 1.0f;
    }
    normalize_vector3_in_place(&step);
    scale_vector4(D_00428554->speed, &step, &step);
    move_board(step.x, step.y, step.z);
    func_00307B40();
}

static inline void subtract(const void *b, const void *a, void *output)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(output)
    }
}

void func_0030BFB0(Walker *walker)
{
    Path *path = &walker->path;
    Point position = {path->position.x, path->position.y, path->position.z, 1.0f};
    Point target = {path->target.x, path->target.y, path->target.z, 1.0f};
    Point step;
    f32 distance;

    subtract(&position, &target, &step);
    distance = D_00428554->speed * path->rate;
    if (length_xyz(&step) <= distance) {
        path->position = path->target;
    } else {
        scale_normalize_xyz_copy_and_return_length(distance, &step, &step);
        move_board(step.x, step.y, step.z);
    }
}
