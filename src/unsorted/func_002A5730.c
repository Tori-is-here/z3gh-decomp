#include "m2c_prelude.h"

typedef struct { f32 start, tail, length, time; s32 state; } PhaseTimer;
void func_002A5730(void *arg0, f32 fparg0)
{
    PhaseTimer *t;
    s32 state;
    *((f32 *)(((s8 *)arg0) + 0x28)) += 1.0f;
    t = (PhaseTimer *)(((u8 *)arg0) + 8);
    state = *((s32 *)(((s8 *)arg0) + 0x18));
    switch (state) {
    case 0:
        if (!(t->time < t->start)) {
            *((s32 *)(((s8 *)arg0) + 0x24)) = 1;
            t->state++;
        }
        t->time += fparg0;
        break;

    case 1:
        if (!(t->length < 0.0f) && !(t->time - t->start <= t->length)) {
            *((s32 *)(((s8 *)arg0) + 0x24)) = 0;
            t->state++;
        }
        t->time += fparg0;
        break;

    case 2:
        if (!(t->time - t->start - t->length <= t->tail)) {
            t->state = state + 1;
        }
        t->time += fparg0;
        break;
    }
}
