#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Actor {
    u8 unknown_0000[0x650];
    f32 joints[0xD0][4];
    u8 unknown_1350[4];
    struct Actor *partner;
} Actor;

typedef struct Target {
    f32 position[4];
    f32 offset[4];
    u8 unknown_20[0x34];
    s16 mode;
    u8 unknown_56[0x16];
    Actor *actor;
    u8 unknown_70[4];
    s32 flags;
    s32 joint;
} Target;

extern void func_0020F360(void *, Actor *, s32, f32, f32);
extern void func_0020F4D0(void *, Actor *, s32, f32);
extern void func_0020F600(void *, Actor *, s32, f32);

static inline void copy_from(void *source, void *output)
{
    asm volatile {
        lqc2 vf1, 0(source)
        sqc2 vf1, 0(output)
    }
}

static inline void blend(void *from, void *to, f32 ratio, void *output)
{
    s32 bits;

    asm volatile {
        lqc2 vf1, 0(from)
        lqc2 vf2, 0(to)
        mfc1 bits, ratio
        nop
        qmtc2.ni bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(output)
    }
}

/* Joints 23 to 25 are not in the table: they lie halfway between two others. */
static inline void get_joint(void *output, Actor *actor, s32 joint)
{
    switch (joint) {
    case 24:
        blend(actor->joints[9], actor->joints[8], 0.5f, output);
        break;
    case 23:
        blend(actor->joints[15], actor->joints[14], 0.5f, output);
        break;
    case 25:
        blend(actor->joints[13], actor->joints[12], 0.5f, output);
        break;
    default:
        copy_from(actor->joints[joint], output);
        break;
    }
}

void func_0020EB30(Target *target)
{
    f32 position[4];

    switch (target->mode) {
    case 0:
        vu_copy(target->position, target->offset);
        break;
    case 1:
        get_joint(target->position, target->actor, target->joint);
        break;
    case 2:
        get_joint(position, target->actor, target->joint);
        vu_add(target->position, position, target->offset);
        break;
    case 3:
        func_0020F4D0(target->position, target->actor, target->joint, target->offset[0]);
        break;
    case 4:
        func_0020F600(target->position, target->actor, target->joint, target->offset[2]);
        break;
    case 5:
        func_0020F360(target->position, target->actor, target->joint, target->offset[0], target->offset[2]);
        break;
    case 6:
        get_joint(target->position, target->actor->partner, target->joint);
        break;
    case 7:
        get_joint(position, target->actor->partner, target->joint);
        vu_add(target->position, position, target->offset);
        break;
    case 8:
        func_0020F4D0(target->position, target->actor->partner, target->joint, target->offset[0]);
        break;
    case 9:
        func_0020F600(target->position, target->actor->partner, target->joint, target->offset[2]);
        break;
    case 10:
        func_0020F360(target->position, target->actor->partner, target->joint, target->offset[0],
                      target->offset[2]);
        break;
    case 11:
        vu_copy(target->position, target->offset);
        target->flags |= 1;
        break;
    case 12:
        vu_copy(target->position, target->offset);
        target->flags |= 0x40;
        target->flags |= 1;
        break;
    }
}
