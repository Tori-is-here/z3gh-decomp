#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *D_00428160;
extern void dispatch_collision_event_slot(s32, s32, void *, void *, u32);
s32 func_00257950(void *unused, u8 *context)
{
    f32 delta[4];
    s32 *arguments = *(s32 **)(context + 0x2C);
    s32 part = arguments[1];
    s32 event = arguments[0];
    s32 slot = arguments[2];
    u8 *actor = ((u8 **)(D_00428160 + 0x8974))[slot] + part * 16;
    vu_subtract(delta, actor + 0x650, actor + 0x7B0);
    dispatch_collision_event_slot(slot, event, actor + 0x650, delta, 0);
    return 1;
}
