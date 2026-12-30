#include "m2c_prelude.h"
#include <stddef.h>
#include "vu_inline.h"
typedef union {u128 align; f32 lane[4];} Vector;
typedef struct Root Root;
typedef struct Obj_00251C20_a0 HandlerProxy;
typedef struct Actor Actor;
struct Actor {u8 pad[0x1350];s32 side;Actor *peer;};
typedef struct {u8 pad[0xcc];f32 magnitude;u32 unused;s32 kind;} Config;
typedef struct {f32 remaining;s16 flags,amount;Actor *actor;Config *config;u8 pad10[0x10];Vector pos,movement;u8 pad40[0x14];Root *attached;} Proxy;
typedef struct {Vector pos,delta;f32 intensity;u8 pad24[4];s32 (*callback)(HandlerProxy *,u32,s32);Proxy *effect;s16 kind,zero;s8 peer_side,actor_side;s16 amount;u32 flags;u8 payload_link[4];} Impact;
extern u8 *D_00428160;
extern s8 D_00428074;
extern void set_character_render_scalar_disabled(Actor *);
extern void set_record_word_0x38_to_minus_one(Root *);
extern void func_0020B650(Root *),func_0020BA90(Root *);
extern void func_0020C220(Root *,const void *,s32);
extern void func_001EAB80(void *);
extern s32 func_00256A20(HandlerProxy *,u32,s32);
static inline f32 frame_step(void) { if (D_00428160 != 0) { return *(f32 *) ((u8 *) D_00428160 + 0x8930); } return (D_00428074 != 3) ? 1.0f : 1.2f; }
s32 func_002540F0(Proxy *p)
{
    s32 flags = p->flags;
    Config *config = p->config;
    Actor *actor = p->actor;
    f32 time;
    if (flags & 0x8000)
        return 1;
    if (!(flags & 0x4000) && (p->remaining <= 12.0f || flags & 0x2000)) {
        set_character_render_scalar_disabled(actor);
        if (p->attached) {
            set_record_word_0x38_to_minus_one(p->attached);
            p->attached = 0;
        }
        p->remaining = 12.0f;
        p->flags |= 0x4000;
    }
    time = p->remaining - frame_step();
    p->remaining = time;
    if (time < 0.0f) {
        p->remaining = 0.0f;
        p->flags |= 0x8000;
    }
    if (p->flags & 0x800) {
        Impact hit;
        {
            Vector *dst = &hit.pos;
            Vector *src = &p->pos;
            vu_copy(dst, src);
        }
        {
            Vector *dst = &hit.delta;
            vu_subtract(dst, &p->pos, &p->movement);
        }
        hit.amount = p->amount;
        hit.intensity = config->magnitude;
        hit.callback = func_00256A20;
        hit.effect = p;
        hit.kind = config->kind;
        hit.zero = 0;
        hit.peer_side = actor->peer->side;
        hit.actor_side = actor->side;
        hit.flags = (p->flags & 0x400) ? (1) : (0);
        func_001EAB80(&hit);
        p->flags &= ~0x400;
    }
    if (p->flags & 0x1000) {
        Vector *dst = &p->pos;
        Vector *src = &p->movement;
        vu_add(dst, dst, src);
    }
    if (p->attached) {
        func_0020C220(p->attached, &p->pos, 0);
        func_0020B650(p->attached);
        if (*((s32 *)(((u8 *)p->attached) + 0x38)) < 0)
            p->attached = 0;
    }
    return 0;
}
