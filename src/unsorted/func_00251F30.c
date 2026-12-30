#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Obj {
 f32 timer;
 s16 flags;
 u8 pad6[2];
 u8 *owner;
 u8 padc[0x14];
 u8 pos[16];
 u8 velocity[16];
 u8 goal[16];
 u8 pad50[4];
 u8 *effect;
 u8 *effect2;
} Obj;
void func_0020B650(u8 *);
void func_00251CB0(Obj *);
f32 squared_distance_between_xyz_points(void *, void *);
extern u8 *D_00427A5C;
extern s8 D_00428074;
extern u8 *D_00428160;
static inline f32 frame_step(void) { if (D_00428160 != 0) { return *(f32 *) ((u8 *) D_00428160 + 0x8930); } return (D_00428074 != 3) ? 1.0f : 1.2f; }
s32 func_00251F30(Obj *p)
{
    u8 *owner = p->owner;
    f32 step;
    f32 remaining;
    s16 flags;
    if (p->flags & 0x8000) {
        return 1;
    }
    step = frame_step();
    remaining = p->timer - step;
    p->timer = remaining;
    if (remaining < 0.0f) {
        if (p->flags & 0x1000) {
            func_00251CB0(p);
        }
    }
    if (p->flags & 8 &&
        squared_distance_between_xyz_points(p->pos, *((u8 **)(owner + 0x1354)) + 0x660) < 16.0f) {
        p->timer = 0.0f;
        p->flags |= -0x8000;
    }
    flags = p->flags;
    if (flags & 0x1000) {
        if (!(squared_distance_between_xyz_points(p->pos, p->goal) <= 16.0f)) {
            u8 *dst = p->pos;
            u8 *src = p->velocity;
            vu_add(dst, dst, src);
        } else {
            p->timer = 0.0f;
        }
    } else {
        if (flags & 8) {
            u8 *dst = p->pos;
            u8 *src = p->velocity;
            vu_add(dst, dst, src);
        }
    }
    if (*((s16 *)(D_00427A5C + 0x918))) {
        flags = p->flags;
        if (!(flags & 8)) {
            p->flags = flags | 8;
        }
    }
    if (p->effect) {
        func_0020B650(p->effect);
        if (*((s32 *)(p->effect + 0x38)) < 0) {
            p->effect = 0;
        }
    }
    if (p->effect2) {
        func_0020B650(p->effect2);
        if (*((s32 *)(p->effect2 + 0x38)) < 0) {
            p->effect2 = 0;
        }
    }
    return 0;
}
