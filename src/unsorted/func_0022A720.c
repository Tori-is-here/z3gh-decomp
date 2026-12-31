#include "m2c_prelude.h"

typedef struct Request {
    s32 attacker;
    s32 target;
    s32 damage;
} Request;

typedef struct Status {
    u8 unknown_00[0x52];
    s16 last;
    s16 total;
    s16 best;
} Status;

typedef struct Gauge {
    s32 flags;
    s32 unknown_04;
    s32 damage;
    s32 total;
} Gauge;

extern void *func_0021EC40(u32);
extern s32 *func_0021EA50(s32);
extern void func_0023E750(s32, s32);

void func_0022A720(Request *request)
{
    Gauge *gauge;
    s32 *life;
    Status *status;

    status = func_0021EC40(request->attacker);
    gauge = func_0021EC40(request->target);
    life = func_0021EA50(request->target);
    if (gauge->flags & 8) {
        gauge->flags &= ~8;
        gauge->damage = 0;
        gauge->total = 0;
    }
    func_0023E750(request->target, request->damage);
    gauge->flags |= 0x1004;
    if (life[1] < request->damage)
        gauge->damage += life[1];
    else
        gauge->damage += request->damage;
    if (gauge->total >= 10000)
        gauge->total = 9999;
    gauge->total += request->damage;
    status->last = request->damage;
    status->total = gauge->total;
    if (status->total > status->best)
        status->best = status->total;
}
