#include "m2c_prelude.h"
#include "vu_inline.h"

/* Moves the particles of an emitter, blends their colour and wraps them around its box. */
typedef union Vector {
    f32 v[4];

    struct {
        f32 x, y, z, w;
    } position;
} __attribute__((aligned(16))) Vector;

typedef struct Config {
    u8 unknown_00[0x30];
    Vector color;
    f32 fraction;
    u8 unknown_44[0xC];
    f32 period;
} Config;

typedef struct Node {
    struct Node *next;
    u8 unknown_04[0xC];
    Vector position;
    Vector speed;
    Vector color;
} Node;

typedef struct Emitter {
    u8 unknown_00[0x14];
    Config *config;
    u8 unknown_18[0x24];
    Node *first;
    u8 unknown_40[4];
    Node *end[2];
} Emitter;

extern f32 D_004D346C[];
extern void func_001481F0(f32, Vector *, Vector *);

static inline void vu_mix(void *dst, void *first, void *second, f32 fraction)
{
    u32 bits;
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, fraction
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(dst)
    }
}

s32 FUN_00201150(Emitter *emitter)
{
    Config *config = emitter->config;
    Node *node = emitter->first;
    Vector scaled;
    f32 period;
    f32 half;
    Node *end;

    end = (Node *)emitter->end;
    while (node != end) {
        Config *current = config;

        func_001481F0(D_004D346C[0], &scaled, &node->speed);
        vu_add(&node->position, &node->position, &scaled);
        {
            Vector white = {{1.0f, 1.0f, 1.0f, 1.0f}};
            vu_mix(&node->color, &white, &config->color, current->fraction);
        }
        period = config->period;
        half = 0.5f * period;
        if (node->position.v[0] < -half)
            node->position.v[0] += period;
        if (node->position.v[0] > half)
            node->position.v[0] -= period;
        if (node->position.v[1] < -half)
            node->position.v[1] += period;
        if (node->position.v[2] < -half)
            node->position.v[2] += period;
        if (node->position.v[2] > half)
            node->position.v[2] -= period;
        node = node->next;
    }
    return 0;
}
