#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Rect {
    f32 left, top, right, bottom;
} Rect;

typedef struct Instance {
    struct Instance *next;
    struct Instance *previous;
    s32 unknown_08;
    s32 flags;
    u8 unknown_10[0x30];
    Rect first;
    Rect second;
    Rect third;
} Instance;

typedef struct Descriptor {
    s32 unknown_00;
    s32 kind;
    s32 mask;
} Descriptor;

typedef struct Owner {
    u8 unknown_00[8];
    s32 flags;
    u8 unknown_0C[8];
    Descriptor *descriptor;
    u8 unknown_18[0x30];
    Instance *last;
    s32 count;
} Owner;

typedef struct Nested {
    u8 unknown_00[8];
    s32 flags;
    u8 unknown_0C[4];
    void *resource;
    Descriptor *descriptor;
    s32 unknown_18;
    Owner *owner;
} Nested;

typedef struct Sample {
    u8 unknown_00[0xC];
    s32 flags;
    u8 unknown_10[0x10];
    u8 unknown_20[0x10];
} Sample;

typedef struct Request {
    void *resource;
    Owner *owner;
    Descriptor *descriptor;
    Instance *instance;
    void *first;
    void *second;
    void *third;
    void *fourth;
} Request;

typedef struct Handler {
    void (*create)(Request *);
    void (*others[3])(void);
} Handler;

extern s32 D_00428258;
extern Instance *D_004DBF00[];
extern Handler D_004046B0[];
extern void *memset(void *, s32, u32);

static inline Instance *get_next_instance(void)
{
    Instance *instance = D_004DBF00[D_00428258];

    D_00428258++;
    if (D_00428258 >= 0x800)
        D_00428258 = 0;
    return instance;
}

static inline void append(Owner *owner, Instance *instance)
{
    instance->previous = owner->last;
    instance->next = owner->last->next;
    owner->last->next = instance;
    owner->last = instance;
    owner->count++;
}

static inline void flip_horizontal(s32 flags, Instance *instance, Rect *rect)
{
    if ((flags ^ instance->flags) & 8) {
        f32 left;

        instance->flags ^= 8;
        left = rect->left;
        rect->left = rect->right;
        rect->right = left;
    }
}

static inline void flip_vertical(s32 flags, Instance *instance, Rect *rect)
{
    if ((flags ^ instance->flags) & 0x10) {
        f32 top;

        instance->flags ^= 0x10;
        top = rect->top;
        rect->top = rect->bottom;
        rect->bottom = top;
    }
}

void attach_nested_descriptor_runtime_instance(Nested *nested, Sample *sample)
{
    Request request;
    f32 zero[4];
    Instance *instance;
    Descriptor *descriptor;
    Descriptor *wanted;
    Owner *owner;

    vu_clear(zero);
    memset(&request, 0, sizeof(Request));
    request.resource = nested->resource;
    owner = nested->owner;
    request.owner = owner;
    request.descriptor = owner->descriptor;
    request.first = zero;
    request.third = sample->unknown_10;
    request.fourth = sample->unknown_20;
    request.second = zero;
    if (nested->flags & 0x2000)
        owner->flags |= 0x2000;
    instance = get_next_instance();
    append(request.owner, instance);
    request.instance = instance;
    D_004046B0[*(u16 *)&request.descriptor->kind].create(&request);
    descriptor = request.descriptor;
    wanted = nested->descriptor;
    if (wanted->kind != descriptor->kind)
        return;
    switch (descriptor->kind) {
    case 0x20000:
        instance = request.instance;
        if (wanted->mask & descriptor->mask & 0x20000)
            flip_horizontal(sample->flags, instance, &instance->first);
        if (wanted->mask & descriptor->mask & 0x40000)
            flip_vertical(sample->flags, instance, &instance->first);
        break;
    case 0x20001:
        instance = request.instance;
        if (wanted->mask & descriptor->mask & 0x20) {
            if (sample->flags & 4)
                instance->flags |= 4;
            else
                instance->flags &= ~4;
        }
        if (wanted->mask & descriptor->mask & 0x20000)
            flip_horizontal(sample->flags, instance, &instance->first);
        if (wanted->mask & descriptor->mask & 0x40000)
            flip_vertical(sample->flags, instance, &instance->first);
        break;
    case 0x20002:
        instance = request.instance;
        if (wanted->mask & descriptor->mask & 0x20000)
            flip_horizontal(sample->flags, instance, &instance->second);
        if (wanted->mask & descriptor->mask & 0x40000)
            flip_vertical(sample->flags, instance, &instance->second);
        break;
    case 0x20003:
        instance = request.instance;
        if (wanted->mask & descriptor->mask & 0x20000)
            flip_horizontal(sample->flags, instance, &instance->third);
        if (wanted->mask & descriptor->mask & 0x40000)
            flip_vertical(sample->flags, instance, &instance->third);
        break;
    }
}
