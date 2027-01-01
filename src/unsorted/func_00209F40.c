#include "m2c_prelude.h"

#include "vector4.h"
#include "vu_inline.h"

typedef struct Instance {
    struct Instance *next;
    struct Instance *previous;
    f32 elapsed;
    s32 flags;
    Vector4 position;
    Vector4 velocity;
    Vector4 rotation;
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
    f32 angle;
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

#define GET_INDEX(kind) (((s32)(kind)) & 0xFFFF)

extern s32 D_00428258;
extern f32 D_004D3468[];
extern f32 D_004D346C[];
extern Instance *D_004DBF00[];
extern Handler D_004046B0[];
extern u32 advance_pseudorandom_state(s32);
extern void func_0020D200(f32 *, f32);
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void write_motion_matrix_from_quaternion(void *, void *, void *);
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

static inline void copy_vector(const f32 *vector, f32 *output)
{
    asm volatile { lqc2 vf1, 0(vector)
 sqc2 vf1, 0(output)
    }
}

/* Moves an emitter and lets each of its children create new particles in a random direction inside a cone. */
s32 func_00209F40(Node *node)
{
    Instance *instance;
    Vector4 motion;
    Request request;
    Descriptor *descriptor;
    Node *child;
    Vector4 offset;
    Vector4 velocity;
    Vector4 direction;
    Node *end;
    instance = node->instance;
    descriptor = node->descriptor;
    instance->elapsed += D_004D3468[0];
    if (instance->elapsed <= 0.0f)
        return 0;
    if (-1.0f != descriptor->duration && !(instance->elapsed < descriptor->duration))
        return 1;
    scale_vector4(D_004D346C[0], motion.v, instance->velocity.v);
    vu_add(&instance->position, &instance->position, &motion);
    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    write_motion_matrix_from_quaternion(NULL, instance->rotation.v, NULL);
    end = (Node *)(&node->end);
    child = node->first;
    while (child != end) {
        child->timer += descriptor->rate * D_004D3468[0];
        while (child->timer >= 1.0f) {
            child->timer -= 1.0f;
            if (descriptor->limit != -1.0f && child->count < descriptor->limit) {
                func_0020D200(direction.v, 2.0f * descriptor->angle * 3.1415927f / 360.0f);
                vu_transform_direction(&direction, &direction);
                scale_vector4(descriptor->offset + descriptor->offset_variation *
                                                       ((advance_pseudorandom_state(8) & 0xFF) / 255.0f),
                              velocity.v, direction.v);
                copy_vector(velocity.v, offset.v);
                {
                    f32 speed =
                        ((advance_pseudorandom_state(8) & 0xFF) / 255.0f) * descriptor->speed_variation +
                        descriptor->speed;
                    scale_vector4(speed, velocity.v, direction.v);
                }
                request.resource = node->resource;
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
                } break;
                case 0x20000: {
                    Instance *created = get_next_instance();

                    append(request.owner, created);
                    request.instance = created;
                    D_004046B0[GET_INDEX(request.descriptor->kind)].create(&request);
                } break;
                }
            }
        }
        child = child->next;
    }
    pop_vu_register_states(1);
    return 0;
}
