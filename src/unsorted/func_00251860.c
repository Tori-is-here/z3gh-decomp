#include "m2c_prelude.h"
#include <stddef.h>
#include "vu_inline.h"
typedef union { u128 align; f32 lane[4]; } Vector;
typedef struct Root Root;
typedef struct Obj_00251C20_a0 HandlerProxy;
typedef struct Actor Actor;
struct Actor { u8 pad00[0x1350]; s32 side; Actor *peer; };
typedef struct { u8 pad00[0xd4]; s32 kind; } Config;
typedef struct {
    f32 remaining; s16 flags,amount; Actor *actor; Config *config;
    u8 pad10[0x10]; Vector pos,movement;
    u8 pad40[4]; Root *attached; u32 field48; f32 time,elapsed;
} Proxy;
typedef struct {
    Vector pos,delta; f32 intensity; u8 pad24[4];
    s32 (*callback)(HandlerProxy *,u32,s32); Proxy *effect;
    s16 kind,zero; s8 peer_side,actor_side; s16 amount; u32 flags; u8 payload_link[4];
} Impact;
extern u8 *D_00428160;
extern s8 D_00428074;
extern void func_001EAB80(void *);
extern void func_0020B650(Root *);
extern s32 func_00256A20(HandlerProxy *,u32,s32);
static inline s32 is_flashing(void) { return (D_00428160 != 0) ? ((*((s8 *) (D_00428160 + 0x8af2)) != 0) && ((*((f32 *) (D_00428160 + 0x895c))) > 0.0f)) : 0; }
s32 func_00251860(Proxy *p)
{
    Config *config = p->config;
    Actor *actor = p->actor;
    f32 step;
    f32 time;
    if (p->flags & 0x8000)
        return 1;
    if (is_flashing())
        return 0;
    if (D_00428160)
        step = *((f32 *)(D_00428160 + 0x8930));
    else
        step = (D_00428074 != 3) ? (1.0f) : (1.2f);
    time = p->remaining - step;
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
        hit.intensity = p->time;
        hit.callback = func_00256A20;
        hit.effect = p;
        hit.kind = config->kind;
        hit.zero = 0;
        hit.peer_side = actor->peer->side;
        hit.actor_side = actor->side;
        hit.flags = (p->flags & 0x400) ? (1) : (0);
        hit.flags |= 4;
        hit.flags |= 0x80;
        func_001EAB80(&hit);
        p->flags &= ~0x400;
    }
    if (!(p->elapsed <= 40.0f) && p->flags & 0x1000) {
        Vector *dst = &p->pos;
        Vector *src = &p->movement;
        vu_add(dst, dst, src);
    }
    {
        f32 elapsed_step;
        if (D_00428160)
            elapsed_step = *((f32 *)(D_00428160 + 0x8930));
        else
            elapsed_step = (D_00428074 != 3) ? (1.0f) : (1.2f);
        p->elapsed += elapsed_step;
    }
    if (p->attached) {
        func_0020B650(p->attached);
        if (*((s32 *)(((u8 *)p->attached) + 0x38)) < 0) {
            p->attached = 0;
            return 1;
        }
    }
    return 0;
}
