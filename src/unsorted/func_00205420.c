#include "m2c_prelude.h"
#include "vector_math.h"
#include "vu_inline.h"

typedef struct Event Event;
typedef union {
    s128 alignment;
    f32 component[4];
} DescriptorVector;

extern f32 D_004D346C[];

void func_00205420(s32 context, Event *event, void *data)
{
    DescriptorVector change;
    DescriptorVector direction;
    DescriptorVector origin;
    const u8 *e = (const u8 *)event;
    f32 frame = D_004D346C[0];
    {
        f32 *dst = origin.component;
        const u8 *source = e + 0x30;
        vu_copy(dst, (void *)source);
    }
    if (((void *)(*((const u32 *)(e + 8)) & 1u)) != 0) {
        f32 *dst;
        const u8 *source;
        source = ((const u8 *)context) + 0x10;
        dst = origin.component;
        vu_add(dst, dst, (void *)source);
    }
    {
        f32 *dst;
        dst = direction.component;
        vu_subtract(dst, ((u8 *)data) + 0x10, origin.component);
    }
    normalize_vector3_in_place(direction.component);
    scale_vector4(change.component, direction.component,
                  0.5f * (frame * (*((const f32 *)(e + 0x40)) * frame)));
    {
        u8 *position = ((u8 *)data) + 0x10;
        const f32 *delta = change.component;
        vu_add(position, position, (void *)delta);
    }
    scale_vector4(change.component, direction.component, *((const f32 *)(e + 0x40)) * frame);
    {
        u8 *velocity = ((u8 *)data) + 0x20;
        const f32 *delta = change.component;
        vu_add(velocity, velocity, (void *)delta);
    }
}
