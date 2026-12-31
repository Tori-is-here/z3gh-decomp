#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Instance {
    struct Instance *next;
    struct Instance *previous;
    f32 elapsed;
} Instance;

typedef struct Descriptor {
    s32 unknown_00;
    s32 kind;
    s32 mode;
    u8 unknown_0C[0x44];
    f32 duration;
    f32 speed;
    f32 edge_speed;
    f32 velocity;
    f32 rate;
    f32 rise;
    Vector4 *axis;
    Vector4 *origin;
    u32 count;
    Vector4 *starts[8];
    Vector4 *ends[8];
} Descriptor;

typedef struct Node {
    struct Node *next;
    struct Node *previous;
    s32 flags;
    s32 unknown_0C;
    void *resource;
    Descriptor *descriptor;
    struct Node *owner;
    void *unknown_1C;
    Instance *instance;
    f32 timer;
    struct Node *first;
    s32 unknown_2C;
    struct Node *end;
    u8 unknown_34[0x14];
    Instance *last;
    s32 count;
} Node;

typedef struct Request {
    void *resource;
    Node *owner;
    Descriptor *descriptor;
    Instance *instance;
    f32 *first;
    f32 *second;
    f32 *third;
    f32 *fourth;
} Request;

typedef struct Handler {
    void (*create)(Request *);
    void (*others[3])(void);
} Handler;

extern s32 D_00428258;
extern f32 D_004D3468[];
extern Vector4 D_004D3470[];
extern Vector4 D_004D3490[];
extern Instance *D_004DBF00[];
extern Handler D_004046B0[];
extern u32 advance_pseudorandom_state(s32);
extern void normalize_vector3_in_place(f32 *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, f32 *, f32 *);
extern void scale_vector4(f32, f32 *, const f32 *);

static inline Instance *get_next_instance(void)
{
    Instance *instance = D_004DBF00[D_00428258];
    D_00428258++;
    if (D_00428258 >= 0x800)
        D_00428258 = 0;
    return instance;
}

static inline void append(Node *owner, Instance *instance)
{
    instance->previous = owner->last;
    instance->next = owner->last->next;
    owner->last->next = instance;
    owner->last = instance;
    owner->count++;
}

static inline void vu_interpolate(void *second, void *first, void *out, f32 rate)
{
    f32 value = rate;
    u32 bits;
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, value
        nop
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(out)
    }
}

static inline void get_difference(void *first, void *out, void *second)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void add_to(void *b, void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(a)
    }
}

s32 func_00204BA0(Node *owner)
{
    Request request;
    Vector4 position;
    Vector4 up;
    Vector4 velocity;
    Vector4 direction;
    Vector4 zero;
    Vector4 side;
    Vector4 start;
    Vector4 finish;
    Descriptor *descriptor = owner->descriptor;
    Node *child;
    Node *end;
    f32 random;
    s32 index;
    Instance *created;
    Instance *instance;

    instance = owner->instance;
    instance->elapsed += D_004D3468[0];
    if (descriptor->duration != -1.0f && !(instance->elapsed < descriptor->duration))
        return 1;
    child = owner->first;
    end = (Node *)&owner->end;
    while (child != end) {
        if (descriptor->mode == 1) {
            if ((advance_pseudorandom_state(8) & 0xFF) / 255.0f <= descriptor->rate)
                child->timer += 1.0f;
        } else {
            child->timer += descriptor->rate * D_004D3468[0];
        }
        while (child->timer >= 1.0f) {
            child->timer -= 1.0f;
            random = (advance_pseudorandom_state(8) & 0xFF) / 255.0f;
            index = advance_pseudorandom_state(4) % descriptor->count;
            vu_clear(&zero);
            vu_subtract(&start, descriptor->starts[index], descriptor->origin);
            vu_subtract(&finish, descriptor->ends[index], descriptor->origin);
            if (index == 2 || index == 3 || index == 5 || index == 6)
                finish.position.y -= 3.0f;
            vu_interpolate(&finish, &start, &position, random);
            get_difference(D_004D3470, &direction, descriptor->origin);
            random = (advance_pseudorandom_state(8) & 0xFF) / 255.0f;
            if ((index == 2 || index == 3 || index == 5 || index == 6) && random <= 0.3f) {
                scale_normalize_xyz_copy_and_return_length(descriptor->edge_speed, direction.v, direction.v);
                add_to(&direction, &position);
            } else {
                scale_normalize_xyz_copy_and_return_length(descriptor->speed, direction.v, direction.v);
                add_to(&direction, &position);
            }
            if (descriptor->mode == 0 || descriptor->mode == 2) {
                if (descriptor->axis != NULL) {
                    vu_cross(&side, descriptor->axis, &direction);
                    normalize_vector3_in_place(side.v);
                    vu_copy(&up, descriptor->axis);
                    random = (advance_pseudorandom_state(8) & 0xFF) / 255.0f;
                    random = (advance_pseudorandom_state(1) & 1) ? random : -random;
                    scale_vector4(random, direction.v, side.v);
                    scale_vector4(3.0f, up.v, up.v);
                    add_to(&up, &direction);
                } else {
                    random = (advance_pseudorandom_state(8) & 0xFF) / 255.0f;
                    random = (advance_pseudorandom_state(1) & 1) ? random : -random;
                    scale_vector4(random, direction.v, D_004D3490[0].v);
                    direction.position.y += descriptor->rise;
                }
                normalize_vector3_in_place(direction.v);
            } else if (descriptor->mode == 1) {
                direction.position.x = 0.0f;
                direction.position.z = 0.0f;
                direction.position.w = 1.0f;
                direction.position.y = 1.0f;
                scale_vector4(3.0f, direction.v, direction.v);
                add_to(&direction, &position);
                vu_clear(&direction);
            }
            scale_vector4(descriptor->velocity, velocity.v, direction.v);
            request.resource = owner->resource;
            request.owner = child;
            request.descriptor = child->descriptor;
            request.third = zero.v;
            request.fourth = zero.v;
            request.first = position.v;
            request.second = velocity.v;
            created = get_next_instance();
            append(request.owner, created);
            request.instance = created;
            D_004046B0[request.descriptor->kind & 0xFFFF].create(&request);
        }
        child = child->next;
    }
    return 0;
}
