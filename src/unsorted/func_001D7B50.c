#include "m2c_prelude.h"
#include "vector_math.h"

typedef union {
    u128 alignment;
    f32 v[4];
} ShotVector;

typedef struct {
    ShotVector position;
    ShotVector velocity;
    ShotVector target;
    ShotVector bearing;
    void *task;
    f32 elapsed;
    s16 active;
    s16 selector;
    s8 candidate;
    s8 mode;
    s8 character_code;
    s8 render_id;
} ShotSlot;
typedef struct ShotActor ShotActor;

struct ShotActor {
    u8 reserved000[0x150];
    ShotSlot slots[16];
    u8 reserved650[0xD00];
    s32 render_id;
    ShotActor *opponent;
    u8 reserved1358[0xCB6];
    s8 unknown_200E;
};

typedef struct {
    u8 reserved00[0x30];
    ShotSlot *slot;
} ShotTask;

typedef struct {
    ShotVector end;
    ShotVector start;
    f32 radius;
    s32 active;
    s32 (*callback)(ShotSlot *, u32);
    ShotSlot *slot;
    s16 enabled;
    s16 reserved32;
    s8 opponent_id;
    s8 actor_id;
    s16 effect_kind;
    s32 first_update;
    u8 queue_link[4];
} ShotEvent;

#define PAUSED(scene) (*(s32 *)((scene) + 0x892C))
#define FROZEN(scene) (*(s8 *)((scene) + 0x8AF2))
#define ENDING(scene) (*(s8 *)((scene) + 0x8AF9))
#define SPEED(scene) (*(f32 *)((scene) + 0x8930))

extern u8 *g_render_data_base;
extern void retire_tcb_record(void *);
extern void func_001EAB80(void *);
extern s32 func_001D74B0(ShotSlot *, u32);

static inline void copy(f32 *out, f32 *in)
{
    asm volatile {
        lqc2 vf1, 0(in)
        sqc2 vf1, 0(out)
    }
}

static inline void approach(f32 *out, f32 *old, f32 *desired, f32 fraction)
{
    u32 bits;
    asm {
        lqc2 vf1, 0(old)
        lqc2 vf2, 0(desired)
        mfc1 bits, fraction
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz acc, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(out)
    }
}

static inline void subtract(f32 *out, const f32 *a, const f32 *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

void func_001D7B50(void *task_record)
{
    ShotTask *task = task_record;
    u8 *scene = g_render_data_base;
    ShotSlot *slot = task->slot;
    ShotActor *actor = (ShotActor *)(scene + (u32)slot->character_code * 0x2030 + 0x830);
    const ShotVector *target;
    f32 rate;
    ShotVector delta;
    ShotVector movement;
    ShotVector velocity_unit;
    ShotEvent event;
    if (PAUSED(scene) != 0) {
        return;
    }
    if (ENDING(scene) != 0) {
        retire_tcb_record(task);
        slot->active = 0;
        slot->task = 0;
        return;
    }
    if (FROZEN(scene) != 0) {
        return;
    }

    if ((slot->active <= 0) || (slot->task != task)) {
        retire_tcb_record(task);
        return;
    }
    if ((slot->mode == 1) && (actor->opponent->slots[slot->candidate].active <= 0))
        slot->mode = 0;
    rate = 0.0f;
    switch (slot->mode) {
    case 0:
        rate = 0.02f;
        if (actor->opponent->unknown_200E == -1) {
            rate = 0.02f;
        } else {
            rate = 0.02f;
        }
        target = &slot->target;
        break;

    case 1:
        rate = 0.05f;
        target = &actor->opponent->slots[slot->candidate].position;
        break;

    case 2:

    default:
        if (!(slot->elapsed < 120.0f)) {
            retire_tcb_record(task);
            slot->active = 0;
            slot->task = 0;
            return;
        }
        target = 0;
        break;
    }

    if (target != 0) {
        subtract(delta.v, target->v, slot->position.v);
        normalize_vector3_in_place(delta.v);
        if (dot_product_xyz(delta.v, slot->bearing.v) < 0.0f) {
            s32 next;
            if ((slot->elapsed > 12.0f))
                next = 2;
            else
                next = 0;
            slot->mode = (s8)next;
            goto integrate;
        }
        scale_vector4(delta.v, delta.v, 3.8f);
        {
            f32 fraction;
            f32 requested = 0.01f + (rate * slot->elapsed);
            if (requested < 0.25f)
                fraction = requested;
            else
                fraction = 0.25f;
            approach(slot->velocity.v, slot->velocity.v, delta.v, fraction);
        }
        subtract(delta.v, target->v, slot->position.v);
        if (squared_length_xyz(delta.v) <= 96.04f) {
            slot->mode = 2;
            goto integrate;
        }
        normalize_xyz_copy_and_return_length(delta.v, delta.v);
        normalize_xyz_copy_and_return_length(velocity_unit.v, slot->velocity.v);
        {
            f32 facing = dot_product_xyz(delta.v, velocity_unit.v);
            f32 elapsed = slot->elapsed;
            if ((!(elapsed <= 12.0f)) && (facing < (elapsed / 90.0f)))
                slot->mode = 2;
        }
    }
integrate:
    scale_vector4(movement.v, slot->velocity.v, SPEED(scene));

    copy(delta.v, slot->position.v);
    {
        f32 *move = movement.v;
        f32 *pos = slot->position.v;
        asm volatile {
            lqc2 vf1, 0(pos)
            lqc2 vf2, 0(move)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(pos)
        }
    }
    copy(event.end.v, slot->position.v);
    copy(event.start.v, delta.v);
    {
        s32 active;
        s32 opponent_id;
        s32 first_update;
        event.radius = 6.0f;
        active = slot->active;
        event.active = active;
        event.callback = func_001D74B0;
        event.enabled = 1;
        event.slot = slot;
        event.reserved32 = 0;
        if (target != 0)
            opponent_id = actor->opponent->render_id;
        else
            opponent_id = -1;
        event.opponent_id = (s8)opponent_id;
        event.actor_id = (s8)actor->render_id;
        event.effect_kind = 0x32;
        if (0.0f == slot->elapsed)
            first_update = 1;
        else
            first_update = 0;
        event.first_update = first_update;
    }
    func_001EAB80(&event);
    slot->elapsed += SPEED(scene);
}
