#include "m2c_prelude.h"

typedef struct Particle {
    struct Particle *next;
    struct Particle *previous;
} Particle;

typedef struct Shape {
    s32 unknown_00;
    u16 kind;
} Shape;

typedef struct Node {
    struct Node *next;
    u8 unknown_04[0x10];
    Shape *shape;
    u8 unknown_18[0xC];
    f32 pending;
    u8 unknown_28[0x20];
    Particle *last;
    s32 count;
} Node;

typedef struct Speed {
    u8 unknown_00[0x50];
    f32 scale;
} Speed;

typedef struct Emitter {
    u8 unknown_00[0x24];
    Speed *speed;
    u8 unknown_28[8];
    f32 limit;
    f32 rate;
    f32 height;
    u8 unknown_3C[4];
    f32 width;
    f32 left;
    f32 depth;
    f32 front;
} Emitter;

typedef struct Timer {
    u8 unknown_00[8];
    f32 time;
} Timer;

typedef struct Owner {
    u8 unknown_00[0x10];
    void *parent;
    Emitter *emitter;
    u8 unknown_18[8];
    Timer *timer;
    u8 unknown_24[4];
    Node *first;
    u8 unknown_2C[4];
    Node last;
} Owner;

typedef struct Handler {
    void (*start)(void **);
    u8 unknown_04[0xC];
} Handler;

extern f32 D_004D3468[];
extern u8 D_003A7030[];
extern Particle *D_004DBF00[];
extern s32 D_00428258;
extern Handler D_004046B0[];
extern u32 advance_pseudorandom_state(s32);
extern void scale_vector4(f32, f32 *, f32 *);

static inline f32 get_random(void)
{
    return (f32)advance_pseudorandom_state(0x20) / 4294967296.0f;
}

static inline Particle *take_particle(void)
{
    Particle *particle = D_004DBF00[D_00428258];

    D_00428258++;
    if (D_00428258 >= 0x800)
        D_00428258 = 0;
    return particle;
}

static inline void add_particle(Node *node, Particle *particle)
{
    particle->previous = node->last;
    particle->next = node->last->next;
    node->last->next = particle;
    node->last = particle;
    node->count++;
}

s32 func_00203D10(Owner *owner)
{
    void *arguments[8];
    f32 direction[4];
    f32 position[4];
    Emitter *emitter = owner->emitter;
    Speed *speed;
    Node *node;
    Node *last;
    Particle *particle;

    owner->timer->time += D_004D3468[0];
    last = &owner->last;
    arguments[6] = D_003A7030;
    arguments[7] = D_003A7030;
    for (node = owner->first; node != last; node = node->next) {
        if ((f32)node->count < emitter->limit) {
            node->pending += emitter->rate * D_004D3468[0];
            while (node->pending >= 1.0f) {
                node->pending -= 1.0f;
                speed = emitter->speed;
                direction[0] = get_random() - 0.5f;
                direction[1] = get_random() - 0.5f;
                direction[2] = get_random() - 0.5f;
                direction[3] = 1.0f;
                scale_vector4(speed->scale, direction, direction);
                position[0] = emitter->left + emitter->width * get_random();
                position[2] = emitter->front + emitter->depth * get_random();
                position[1] = emitter->height;
                position[3] = 1.0f;
                arguments[0] = owner->parent;
                arguments[1] = node;
                arguments[2] = node->shape;
                arguments[4] = direction;
                arguments[5] = position;
                particle = take_particle();
                add_particle(arguments[1], particle);
                arguments[3] = particle;
                D_004046B0[((Shape *)arguments[2])->kind].start(arguments);
            }
        }
    }
    return 0;
}
