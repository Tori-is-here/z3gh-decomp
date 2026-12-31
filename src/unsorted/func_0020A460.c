#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Instance {
    struct Instance *next;
    struct Instance *previous;
    f32 elapsed;
    s32 flags;
    Vector4 position;
    Vector4 velocity;
} Instance;

typedef struct Descriptor {
    s32 unknown_00;
    s32 kind;
    s32 mask;
    u8 unknown_0C[0x44];
    f32 duration;
    u8 unknown_54[8];
    f32 offset;
    f32 offset_variation;
    u8 unknown_64[4];
    f32 speed;
    f32 speed_variation;
    u8 unknown_70[4];
    f32 limit;
    f32 rate;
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
extern f32 D_004D346C[];
extern Instance *D_004DBF00[];
extern Handler D_004046B0[];
extern u32 advance_pseudorandom_state(s32);
extern void normalize_vector3_in_place(f32 *);
extern Node *process_ordered_resource_descriptor_kind_0x10000(Request *);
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

static inline void add_vectors(const f32 *first, const f32 *second, f32 *output)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(output)
    }
}

static inline void copy_vector(const f32 *vector, f32 *output)
{
    asm volatile {
        lqc2 vf1, 0(vector)
        sqc2 vf1, 0(output)
    }
}

s32 func_0020A460(Node *node)
{
    Instance *created;
    Vector4 motion;
    Descriptor *descriptor;
    Node *child;
    Request request;
    Vector4 offset;
    Node *owner;
    Vector4 velocity;
    Vector4 direction;
    Node *end;
    Instance *instance;
    Node *self = node;
    self = self;
    descriptor = node->descriptor;
    owner = self;
    instance = owner->instance;
    instance->elapsed += D_004D3468[0];
    if (instance->elapsed <= 0.0f)
        return 0;
    if ((descriptor->duration != (-1.0f)) && (!(instance->elapsed < descriptor->duration)))
        return 1;
    scale_vector4(D_004D346C[0], motion.v, instance->velocity.v);
    add_vectors(instance->position.v, motion.v, instance->position.v);
    end = (Node *)(&owner->end);
    child = owner->first;
    for (; child != end;) {
        child->timer += descriptor->rate * D_004D3468[0];
        for (; child->timer >= 1.0f;) {
            child->timer -= 1.0f;
            if (((-1.0f) != descriptor->limit) && (child->count < descriptor->limit)) {
                f32 speed;
                direction.v[0] = ((advance_pseudorandom_state(8) & 0xFF) / 255.0f) - 0.5f;
                direction.v[1] = ((advance_pseudorandom_state(8) & 0xFF) / 255.0f) - 0.5f;
                direction.v[2] = ((advance_pseudorandom_state(8) & 0xFF) / 255.0f) - 0.5f;
                direction.v[3] = 1.0f;
                normalize_vector3_in_place(direction.v);
                scale_vector4(
                    (((advance_pseudorandom_state(8) & 0xFF) / 255.0f) * descriptor->offset_variation) +
                        descriptor->offset,
                    velocity.v, direction.v);
                copy_vector(velocity.v, offset.v);
                speed = (descriptor->speed_variation * ((advance_pseudorandom_state(8) & 0xFF) / 255.0f)) +
                        descriptor->speed;
                scale_vector4(speed, velocity.v, direction.v);
                request.resource = owner->resource;
                request.owner = child;
                request.descriptor = child->descriptor;
                request.third = instance->position.v;
                request.fourth = instance->velocity.v;
                request.first = offset.v;
                request.second = velocity.v;
                switch (child->descriptor->kind & 0xFFFF0000) {
                case 0x10000: {
                    Node *created = process_ordered_resource_descriptor_kind_0x10000(&request);
                    created->owner = request.owner;
                    append(request.owner, (Instance *)created);
                    request.owner = created;
                    request.descriptor = created->descriptor;
                    request.instance = created->instance;
                    break;
                }

                case 0x20000: {
                    created = get_next_instance();
                    append(request.owner, created);
                    request.instance = created;
                    D_004046B0[request.descriptor->kind & 0xFFFF].create(&request);
                    break;
                }
                }
            }
        }

        child = child->next;
    }

    return 0;
}
