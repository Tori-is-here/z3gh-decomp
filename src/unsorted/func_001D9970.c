#include "m2c_prelude.h"
#include "vu_inline.h"
extern s32 func_002D4850(void);
extern void func_001C47C0(u8 *actor, f32 *result);
extern void scale_vector4(f32 scale, void *dst, const void *src);
extern f32 normalize_vector3_in_place(void *vector);
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Actor Actor;
struct Actor {
    u8 unknown_0000[0x40]; Vector position; u8 unknown_0050[0x50]; Vector target, direction; u8 unknown_00C0[0x10]; Vector velocity;
    u8 unknown_00E0[0x570]; Vector center; u8 unknown_0660[0x554]; f32 *ground; u8 unknown_0BB8[0xF4]; s16 action; u8 unknown_0CAE[0x6A6];
    Actor *opponent; u8 unknown_1358[0x4F0]; f32 height; u8 unknown_184C[0x50]; s32 event; u8 unknown_18A0[0x759]; s8 crouched;
};
extern u8 *g_render_data_base;
void func_001D9970(Actor *actor)
{
    s32 mode = func_002D4850();
    Vector *target;
    Vector *direction;
    if ((mode == 0 || mode == 4) && *(f32 *)(g_render_data_base + 0x894C) > 1.0f)
        return;
    target = &actor->target;
    direction = &actor->direction;
    vu_copy(target, &actor->center);
    vu_clear(direction);
    if (*(s16 *)(g_render_data_base + 0x8984) == 0 && actor->event == 0 && actor->opponent->event != 0) {
        target->y = actor->position.y + (actor->crouched ? 1.5f : 6.5f);
        return;
    }
    switch (actor->action) {
    case 16:
    case 20:
    case 22:
    case 17:
    case 40:
        if (actor->position.y <= actor->height + actor->ground[3])
            target->y = 13.0f + actor->height;
        break;
    case 15: {
        f32 limit = actor->position.y + (actor->crouched ? 3.0f : 13.0f);
        if (target->y < limit)
            target->y = limit;
        break;
    }
    case 0:
    case 1:
    case 2:
    case 3:
    case 9:
    case 11:
    case 50:
    case 4:
    case 14:
    case 49:
        target->x = actor->position.x;
        target->z = actor->position.z;
    default:
        target->y = actor->position.y + (actor->crouched ? 3.0f : 13.0f);
        break;
    }
    switch (actor->action) {
    case 9:
    case 11:
        func_001C47C0((u8 *)actor, &direction->x);
        scale_vector4(0.05f, direction, direction);
        break;
    case 40:
        direction->x = 0.0f;
        direction->y = 0.0f;
        direction->z = 1.0f;
        direction->w = 1.0f;
        break;
    case 16:
    case 20:
    case 22:
    case 23:
        vu_copy(direction, &actor->velocity);
        normalize_vector3_in_place(direction);
        break;
    }
}
