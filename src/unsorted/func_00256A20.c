#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Actor {
    u8 unknown_0000[0x7B0];
    f32 point[4];
    u8 unknown_07C0[0x3DC];
    s32 motion;
    u8 unknown_0BA0[0x7B0];
    s32 side;
    struct Actor *partner;
} Actor;

typedef struct Info {
    u8 unknown_00[0x10];
    s16 kind;
    u8 unknown_12[0xBA];
    f32 height;
} Info;

typedef struct Object {
    f32 time;
    s16 flags, energy;
    Actor *actor;
    Info *info;
    f32 unknown_10[4];
    f32 position[4];
} Object;

typedef struct Globals {
    u8 unknown_00[0x7C];
    void *record;
    s16 flags, unknown_82, side;
} Globals;

extern Globals *D_00427A64;
extern s32 func_0024CF70(s32, Actor *);
extern void configure_character_animation_event(Actor *, s32, s32);
extern void func_001E3010(Actor *);
extern void func_002563C0(Object *);
extern void func_00256570(Object *);
extern void func_00256720(Object *);
extern void func_002568B0(Object *);
extern void set_record_word_0x38_to_minus_one(void *);

s32 func_00256A20(Object *object, s32 message, s32 amount)
{
    Actor *actor = object->actor;
    Actor *partner = actor->partner;
    s32 result = 1;
    s32 side;

    switch (message) {
    case 0:
        object->flags &= ~0x800;
        result = 2;
        if (D_00427A64->flags & 0x80) {
            object->time = 32.0f;
            D_00427A64->flags &= ~0x80;
            D_00427A64->flags |= 0x20;
            D_00427A64->side = actor->side;
            func_002563C0(object);
            if (D_00427A64->record != NULL) {
                set_record_word_0x38_to_minus_one(D_00427A64->record);
                D_00427A64->record = NULL;
            }
        }
        if (object->info->kind == 3) {
            if (actor->motion == 10)
                configure_character_animation_event(actor, actor->side + 2, 0x2E);
            else if (actor->motion == 30)
                configure_character_animation_event(actor, actor->side + 2, 0x30);
        }
        if (object->info->kind == 8) {
            vu_copy(object->position, partner->point);
            func_002568B0(object);
        } else {
            func_002568B0(object);
        }
        if (object->info->kind != 12)
            func_00256720(object);
        if (object->info->kind == 2 && actor->motion == 42)
            func_001E3010(actor);
        if (object->info->kind == 12) {
            configure_character_animation_event(actor, 1, 0x3B);
            object->flags &= ~0x800;
            object->flags |= 2;
        }
        if (object->info->kind == 5 || object->info->kind == 16)
            object->flags |= 0x2000;
        break;
    case 1:
        if (object->info->kind != 2 || object->info->kind != 13)
            func_002568B0(object);
        if (object->info->kind != 13) {
            object->flags |= 0x2000;
            object->flags &= ~0x1800;
        }
        break;
    case 2:
        if (amount > 0)
            object->energy -= (s16)(amount / 2);
        result = 0;
        break;
    case 3:
        if (object->info->kind != 2 || object->info->kind != 13)
            func_002568B0(object);
        if (object->info->kind != 13) {
            object->flags |= 0x2000;
            object->flags &= ~0x1800;
        }
        break;
    case 4:
        object->flags |= 0x2000;
        object->flags &= ~0x1800;
        switch (object->info->kind) {
        case 2:
        case 13:
        case 7:
            break;
        case 5:
            func_00256570(object);
            if (actor->motion == 42)
                configure_character_animation_event(actor, actor->side + 2, 0x2C);
            break;
        case 12:
            object->position[1] += 4.5f;
            func_00256570(object);
            break;
        case 8:
            object->position[1] += 1.5f * object->info->height;
            func_00256570(object);
            break;
        default:
            func_00256570(object);
            break;
        }
        break;
    case 5:
        func_002563C0(object);
        result = 0;
        break;
    case 6:
        side = partner->side;
        if (partner->motion == 32) {
            func_0024CF70(15, partner);
            configure_character_animation_event(partner, side + 2, 0x34);
        }
        object->flags |= 0x2000;
        object->flags &= ~0x1800;
        break;
    }
    return result;
}
