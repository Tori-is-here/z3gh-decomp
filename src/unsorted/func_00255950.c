#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *g_render_data_base;
extern s8 D_00428074;
extern void func_00256A20();
extern void func_001EAB80(void *);
extern void set_character_render_scalar_disabled(void *);
extern void func_0020B650(void *);

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Hit {
    Vector position, previous;
    f32 size;
    s32 unknown_24;
    void (*callback)();
    void *work;
    s16 kind;
    s16 unknown_32;
    s8 target;
    s8 owner;
    s16 number;
    u32 flags;
    u32 unknown_3C;
} Hit;

typedef struct Actor {
    u8 unknown_0000[0x1350];
    s32 side;
    struct Actor *opponent;
} Actor;

typedef struct Effect {
    u8 unknown_00[0x38];
    s32 life;
} Effect;

typedef struct Table {
    u8 unknown_00[0x7C];
    Effect *effect;
    s16 flags;
    s16 side;
    s16 owner;
} Table;

typedef struct Struggle {
    Vector position;
    f32 progress;
    s32 state;
    u8 unknown_18[0x1C];
    s16 damage;
    u8 unknown_36[0x43A];
} Struggle;

typedef struct Side {
    u8 unknown_00[0x10];
    Struggle struggle;
} Side;

typedef struct Setup {
    u8 unknown_00[0x50];
    f32 step;
    u8 unknown_54[0x78];
    f32 size;
    s32 unknown_D0;
    s32 kind;
    u8 unknown_D8[8];
    s16 mode;
} Setup;

typedef struct Projectile {
    f32 time;
    s16 flags;
    s16 damage;
    Actor *actor;
    Setup *setup;
    u8 unknown_10[0x10];
    Vector position;
    Vector velocity;
    s32 unknown_40;
    f32 progress;
    Effect *effect;
    Effect *second_effect;
    Effect *third_effect;
} Projectile;

typedef struct Request {
    Vector *position;
    Vector *velocity;
    u8 unknown_08[0x18];
    s16 kind;
    s16 unknown_22;
    s32 unknown_24;
    s32 unknown_28;
} Request;

extern Table *D_00427A64;
extern Side *D_00427A5C;
extern void func_0020BA90(Effect *);
extern f32 distance_between_xyz_points(void *, void *);
extern f32 normalize_vector3_in_place(void *);
extern void scale_vector4(f32, void *, void *);
extern s32 advance_pseudorandom_state(s32);
extern void func_0021A520(s32, Request *);
extern void *memset(void *, s32, u32);

static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return (D_00428074 != 3) ? 1.0f : 1.2f;
}

static inline s32 get_mode(void)
{
    s32 mode = 0;

    if (g_render_data_base != 0)
        mode = *(s16 *)(g_render_data_base + 0x8984);
    return mode;
}

static inline void vu_mix(void *dst, void *a, void *b, f32 ratio)
{
    u32 bits;

    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        mfc1 bits, ratio
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(dst)
    }
}

static inline void set_strength(Projectile *projectile, Setup *setup, Struggle *own, Struggle *other,
                                f32 *size, s16 *damage, u32 *flags)
{
    s16 *state;
    s32 number = projectile->damage;

    *damage = number;
    *flags = (projectile->flags & 0x400) != 0;
    state = &D_00427A64->flags;
    if (*state & 0x100) {
        *size = 2.0f * setup->size;
        *damage = (s16)number + other->damage;
        *flags |= 8;
        *flags |= 0x20;
    } else {
        *size = setup->size;
    }
    if ((*state & 0x80) && own->progress >= 1.0f)
        *size = 10.0f * setup->size;
}

static inline void add_spark(Projectile *projectile)
{
    Request request;
    Vector velocity;

    memset(&request, 0, sizeof(request));
    vu_copy(&velocity, &projectile->velocity);
    request.position = &projectile->position;
    request.velocity = &velocity;
    request.kind = 5;
    request.unknown_28 = 0;
    request.unknown_22 = 0;
    func_0021A520(2, &request);
}

static inline void update_effect(Effect **effect)
{
    func_0020B650(*effect);
    if ((*effect)->life < 0)
        *effect = NULL;
}

s32 func_00255950(Projectile *projectile)
{
    Setup *setup = projectile->setup;
    Actor *actor = projectile->actor;
    Struggle *own = &D_00427A5C[actor->side].struggle;
    Struggle *other = &D_00427A5C[actor->opponent->side].struggle;
    s32 is_released = 1;
    s32 flags = projectile->flags;

    if (flags & 0x8000)
        return 1;
    if (actor->side != D_00427A64->owner && ((D_00427A64->flags & 0x10) || (D_00427A64->flags & 0x20)))
        return 1;
    if (!(flags & 0x4000) &&
        (projectile->time <= 12.0f || (flags & 0x2000) || D_00427A5C[actor->side].struggle.state == -1)) {
        if (get_mode() && (setup->mode == 3 || setup->mode == 4))
            is_released = 0;
        if (is_released) {
            set_character_render_scalar_disabled(actor);
            if (projectile->effect)
                func_0020BA90(projectile->effect);
            projectile->time = 12.0f;
            projectile->flags |= 0x4000;
        }
    }
    if (!(D_00427A64->flags & 0x80)) {
        projectile->time -= frame_step();
        if (projectile->time < 0.0f) {
            projectile->time = 0.0f;
            projectile->flags |= 0x8000;
        }
    }
    if (projectile->flags & 0x800) {
        Hit hit;

        vu_copy(&hit.position, &projectile->position);
        vu_subtract(&hit.previous, &projectile->position, &projectile->velocity);
        set_strength(projectile, setup, own, other, &hit.size, &hit.number, &hit.flags);
        hit.work = projectile;
        hit.unknown_24 = 2;
        hit.callback = func_00256A20;
        hit.kind = 2;
        hit.kind = setup->kind;
        hit.unknown_32 = 0;
        hit.target = actor->opponent->side;
        hit.owner = actor->side;
        func_001EAB80(&hit);
        projectile->flags &= ~0x400;
    }
    if (D_00427A64->flags & 0x80) {
        Vector offset;
        f32 distance;

        vu_mix(&projectile->position, &own->position, &other->position, own->progress);
        distance = distance_between_xyz_points(*(void **)(g_render_data_base + 0x264), &projectile->position);
        vu_copy(&offset, &projectile->velocity);
        normalize_vector3_in_place(&offset);
        vu_negate(&offset, &offset);
        scale_vector4(0.01f * distance, &offset, &offset);
        vu_add(&projectile->position, &projectile->position, &offset);
        if ((u32)(advance_pseudorandom_state(8) & 0xFF) / 255.0f < 0.05f)
            add_spark(projectile);
    } else if (projectile->flags & 0x1000) {
        vu_add(&projectile->position, &projectile->position, &projectile->velocity);
    }
    projectile->progress += setup->step;
    if (projectile->progress > 1.0f)
        projectile->progress -= 1.0f;
    if (projectile->progress < 0.0f)
        projectile->progress += 1.0f;
    if (projectile->effect)
        update_effect(&projectile->effect);
    if (projectile->second_effect)
        update_effect(&projectile->second_effect);
    if (projectile->third_effect)
        update_effect(&projectile->third_effect);
    if (D_00427A64->effect && D_00427A64->side == actor->side) {
        Effect **effect;

        func_0020B650(D_00427A64->effect);
        effect = &D_00427A64->effect;
        if ((*effect)->life < 0)
            *effect = NULL;
    }
    return 0;
}
