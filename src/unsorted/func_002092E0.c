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
    f32 width;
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

extern s32 D_00428258;
extern f32 D_004D3468[];
extern f32 D_004D346C[];
extern Instance *D_004DBF00[];
extern Handler D_004046B0[];
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void save_vu_matrix_and_load_optional(void *);
extern void write_motion_matrix_from_quaternion(void *, f32 *, void *);
extern u32 advance_pseudorandom_state(s32);
extern void func_0012F2D0(u32, f32 *, f32 *);
extern void motion_axis_angle_to_quaternion(f32, f32 *, f32 *);
extern void func_00142D30(f32 *, f32 *, f32 *, f32 *);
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

static inline void append(Instance *instance, Node *owner)
{
    instance->previous = owner->last;
    instance->next = owner->last->next;
    owner->last->next = instance;
    owner->last = instance;
    owner->count++;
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

static inline void get_cross(void *second, void *out, void *first)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf1, vf2, vf1
        sqc2 vf1, 0(out)
    }
}

s32 func_002092E0(Node *node)
{
    f32 sine;
    f32 cosine;
    Vector4 motion;
    Node *end;
    Vector4 position;
    Vector4 velocity;
    Vector4 axis;
    Request request;
    Vector4 side;
    Vector4 rotation;
    Instance *created;
    Descriptor *descriptor = node->descriptor;
    Node *owner = node;
    Node *child;
    Instance *instance;

    instance = owner->instance;
    instance->elapsed += D_004D3468[0];
    if (instance->elapsed <= 0.0f)
        return 0;
    if (descriptor->duration != -1.0f && !(instance->elapsed < descriptor->duration))
        return 1;
    scale_vector4(D_004D346C[0], motion.v, instance->velocity.v);
    vu_add(&instance->position, &instance->position, &motion);
    end = (Node *)&owner->end;
    child = owner->first;
    while (child != end) {
        child->timer += descriptor->rate * D_004D3468[0];
        while (child->timer >= 1.0f) {
            child->timer -= 1.0f;
            if (-1.0f != descriptor->limit && child->count < descriptor->limit) {
                f32 speed;
                f32 angle;

                axis.position.x = 0.0f;
                axis.position.y = 1.0f;
                axis.position.z = 0.0f;
                axis.position.w = 1.0f;
                angle = 32768.0f * (3.1415927f * (2.0f * ((advance_pseudorandom_state(8) & 0xFF) / 255.0f))) /
                        3.141592f;
                func_0012F2D0((s32)angle, &sine, &cosine);
                position.position.x = sine * descriptor->width;
                position.position.y = 0.0f;
                position.position.z = cosine * descriptor->width;
                position.position.w = 1.0f;
                get_cross(&position, &side, &axis);
                normalize_vector3_in_place(side.v);
                motion_axis_angle_to_quaternion(3.1415927f * (2.0f * descriptor->angle) / 360.0f, rotation.v,
                                                side.v);
                func_00142D30(axis.v, axis.v, rotation.v, NULL);
                save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
                write_motion_matrix_from_quaternion(NULL, instance->rotation.v, NULL);
                vu_transform_direction(&position, &position);
                vu_transform_direction(&axis, &axis);
                vu_restore_transform();
                speed = descriptor->offset +
                        (descriptor->offset_variation * ((advance_pseudorandom_state(8) & 0xFF) / 255.0f));
                scale_vector4(speed, velocity.v, axis.v);
                add_to(&velocity, &position);
                speed = descriptor->speed +
                        (descriptor->speed_variation * ((advance_pseudorandom_state(8) & 0xFF) / 255.0f));
                scale_vector4(speed, velocity.v, axis.v);
                request.resource = owner->resource;
                request.owner = child;
                request.descriptor = child->descriptor;
                request.third = instance->position.v;
                request.fourth = instance->velocity.v;
                request.first = position.v;
                request.second = velocity.v;
                switch (child->descriptor->kind & 0xFFFF0000) {
                case 0x10000: {
                    Node *created;

                    created = process_ordered_resource_descriptor_kind_0x10000(&request);
                    created->owner = request.owner;
                    append((Instance *)created, request.owner);
                    request.owner = created;
                    request.descriptor = created->descriptor;
                    request.instance = created->instance;
                    break;
                }

                case 0x20000: {
                    Descriptor *part;

                    created = get_next_instance();
                    append(created, request.owner);
                    request.instance = created;
                    part = request.descriptor;
                    D_004046B0[part->kind & 0xFFFF].create(&request);
                    break;
                }
                }
            }
        }
        child = child->next;
    }

    return 0;
}
