#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector4 {
    f32 x, y, z, w;
} Vector4;

typedef struct Trail {
    u8 unknown_00[0x38];
    s32 time;
} Trail;

typedef struct Source {
    Vector4 position;
    Vector4 direction;
    u8 unknown_20[0x28];
    s16 is_hidden;
} Source;

typedef struct Shot {
    Vector4 position;
    Vector4 direction;
    Vector4 last_direction;
    void *target;
    Source *source;
    u8 unknown_38[8];
    Trail *trail;
    u8 unknown_44[0xC];
    s16 flags;
} Shot;

typedef struct Event {
    Vector4 *position;
    Vector4 *direction;
    void *target;
    s32 unknown_0C;
    s32 unknown_10;
    s16 unknown_14;
    s16 unknown_16;
    s16 unknown_18;
    s16 unknown_1A;
    s32 unknown_1C;
} Event;

extern void (*D_00421A2C[])(Event *);
extern f32 normalize_vector3_in_place(void *);
extern void build_half_angle_quaternion(void *, const void *, const void *);
extern void func_0020C030(Trail *, void *, s32);
extern void func_0020B650(Trail *);

static inline void vu_interpolate(f32 amount, void *dst, void *a, void *b)
{
    u32 value;
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        mfc1 value, amount
        nop
        qmtc2.ni value, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(dst)
    }
}

static inline void send_event(Event event)
{
    D_00421A2C[0](&event);
}

/* Moves a shot along with its source, sends its first event and turns its trail. */
s32 func_0021C8F0(Shot *shot)
{
    Source *source = shot->source;
    void *target = shot->target;

    vu_copy(&shot->position, &source->position);
    vu_copy(&shot->direction, &source->direction);
    if (shot->flags & 1)
        return 1;
    if (source->is_hidden == 0) {
        Event event;

        event.position = &shot->position;
        event.direction = &shot->direction;
        vu_negate(event.direction, event.direction);
        event.target = target;
        send_event(event);
        shot->flags |= 1;
    }
    if (shot->trail != NULL) {
        Vector4 rotation, up, middle;

        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        up.w = 1.0f;
        vu_interpolate(0.5f, &middle, &shot->direction, &shot->last_direction);
        normalize_vector3_in_place(&middle);
        vu_negate(&middle, &middle);
        build_half_angle_quaternion(&rotation, &up, &middle);
        func_0020C030(shot->trail, &rotation, 0);
    }
    vu_copy(&shot->last_direction, &shot->direction);
    if (shot->trail != NULL) {
        func_0020B650(shot->trail);
        if (shot->trail->time < 0)
            shot->trail = NULL;
    }
    return 0;
}
