#include "m2c_prelude.h"

extern s32 func_0021EA20(s32);
extern s32 func_0021EC90(s32);
extern s32 func_0021EC70(s32);
extern s32 func_0021EC40(u32);
extern s32 func_0021EA50(s32);
extern s8 D_00428074;

typedef struct RenderProgressState {
    u32 flags;
    s32 progress;
    s32 countdown;
    s32 interval;
} RenderProgressState;

void func_00242550(s32 selector)
{
    s32 id = func_0021EA20(selector);
    volatile RenderProgressState *pending;
    const RenderProgressState *source;
    const volatile s32 *render;
    s32 limit;
    s32 current;
    u32 flags;
    func_0021EC90(id);
    render = (const volatile s32 *)func_0021EC70(id);
    pending = (volatile RenderProgressState *)func_0021EC40(id);
    source = (const RenderProgressState *)func_0021EA50(id);
    current = source->progress;
    limit = render[2];
    if (current < limit) {
        s32 divisor = (D_00428074 != 3) ? (30) : (25);
        s32 step = ((s32)(limit - current)) / divisor;
        s32 minimum = (D_00428074 != 3) ? (10) : (12);
        if (step < minimum) {
            pending->progress = current + ((D_00428074 != 3) ? (10) : (12));
        } else {
            pending->progress = current + step;
        }
        limit = render[2];
        if (limit < pending->progress) {
            pending->progress = limit;
        }
    } else {
        pending->progress = limit;
    }
    flags = pending->flags;
    if ((flags & 8u) != 0) {
        if (pending->countdown > 0) {
            s32 divisor = (D_00428074 != 3) ? (30) : (25);
            s32 step = pending->interval / divisor;
            s32 minimum = (D_00428074 != 3) ? (10) : (12);
            if (step < minimum) {
                s32 low = (D_00428074 != 3) ? (10) : (12);
                pending->countdown = pending->countdown - low;
            } else {
                pending->countdown = pending->countdown - step;
            }
        } else {
            pending->flags = flags ^ 8u;
            pending->interval = 0;
        }
    }
}
