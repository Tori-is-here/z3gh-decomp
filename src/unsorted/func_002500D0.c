#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *g_render_data_base;
extern s8 D_00428074;

typedef struct Table {
    u8 unknown_00[0x74];
    s32 is_hit[2];
    s32 unknown_7C;
    s16 flags;
} Table;

extern Table *D_00427A64;
extern void func_00256A20();
extern void func_001EAB80(void *);
extern void set_character_render_scalar_disabled(void *);
extern void set_record_word_0x38_to_minus_one(void *);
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
    u8 unknown_0000[0xB9C];
    s32 animation;
    u8 unknown_0BA0[0x10C];
    s16 state;
    u8 unknown_0CAE[0x6A2];
    s32 side;
    struct Actor *opponent;
} Actor;

typedef struct Effect {
    u8 unknown_00[0x38];
    s32 life;
} Effect;

typedef struct Setup {
    u8 unknown_00[0xCC];
    f32 size;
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
    u8 unknown_40[0x14];
    Effect *effect;
    u8 unknown_58[4];
    f32 progress;
} Projectile;

extern f32 D_004D346C[];

static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return (D_00428074 != 3) ? 1.0f : 1.2f;
}

s32 func_002500D0(Projectile *projectile)
{
    s32 flags = projectile->flags;
    Setup *setup = projectile->setup;
    Actor *actor = projectile->actor;
    s32 side = actor->side;

    if (flags & 0x8000)
        return 1;
    if (!(flags & 0x4000) && (projectile->time <= 12.0f || (flags & 0x2000))) {
        set_character_render_scalar_disabled(actor);
        if (projectile->effect) {
            set_record_word_0x38_to_minus_one(projectile->effect);
            projectile->effect = NULL;
        }
        projectile->time = 12.0f;
        projectile->flags |= 0x4000;
    }
    if (projectile->flags & 0x1000) {
        projectile->velocity.y += -24.0f * D_004D346C[0];
        vu_add(&projectile->position, &projectile->position, &projectile->velocity);
    }
    projectile->time -= frame_step();
    if (projectile->time < 0.0f) {
        projectile->time = 0.0f;
        projectile->flags |= 0x8000;
    }
    if ((projectile->flags & 0x800) || (projectile->flags & 2)) {
        Hit hit;

        vu_copy(&hit.position, &projectile->position);
        vu_subtract(&hit.previous, &projectile->position, &projectile->velocity);
        hit.size = setup->size;
        hit.callback = func_00256A20;
        hit.work = projectile;
        if (actor->animation == 0x10) {
            if (projectile->progress < 0.5f) {
                hit.kind = 2;
                hit.number = projectile->damage;
            } else if (projectile->progress >= 0.5f && projectile->progress < 0.75f) {
                hit.kind = 4;
                hit.number = 0.25f * projectile->damage;
            } else if (projectile->progress >= 0.75f && projectile->progress < 0.9f) {
                hit.kind = 3;
                hit.number = 1.2f * projectile->damage;
            } else {
                hit.kind = 3;
                hit.number = 1.5f * projectile->damage;
            }
        } else {
            if (projectile->progress < 0.25f) {
                hit.kind = 2;
                hit.number = projectile->damage;
            } else if (projectile->progress >= 0.25f && projectile->progress < 0.5f) {
                hit.kind = 4;
                hit.number = 0.25f * projectile->damage;
            } else if (projectile->progress >= 0.5f && projectile->progress < 0.75f) {
                hit.kind = 3;
                hit.number = 1.2f * projectile->damage;
            } else {
                hit.kind = 3;
                hit.number = 1.5f * projectile->damage;
            }
        }
        hit.unknown_32 = 0;
        hit.target = actor->opponent->side;
        hit.owner = actor->side;
        hit.flags = (projectile->flags & 0x400) != 0;
        hit.flags |= 4;
        if (projectile->flags & 2)
            hit.flags |= 0x10;
        func_001EAB80(&hit);
        projectile->flags &= ~0x400;
    }
    if (projectile->time < 50.0f && D_00427A64->is_hit[side]) {
        projectile->flags |= 0x1000;
        projectile->flags |= 0x800;
        D_00427A64->is_hit[side] = 0;
    } else if (!(projectile->time < 50.0f)) {
        switch (actor->state) {
        case 0x14:
        case 0x19:
        case 0x10:
            projectile->flags |= 0x8000;
            break;
        }
    }
    if (projectile->effect) {
        func_0020B650(projectile->effect);
        if (projectile->effect->life < 0)
            projectile->effect = NULL;
    }
    return 0;
}
