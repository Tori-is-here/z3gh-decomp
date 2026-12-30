#include "m2c_prelude.h"

M2C_UNK func_002112E0();
extern s8 D_00428074;
extern u8 *D_00428160;
extern void func_00262770();

static inline f32 getspd(void)
{
  if (D_00428160 != 0) return *((f32 *) (D_00428160 + 0x88F0));
  else if (D_00428074 == 3) return 1.2f;
  else return 1.0f;
}

typedef struct { u8 pad[0x10]; void *fn; u8 pad14[0x16]; s8 id; f32 cur; f32 end; } TimerSlot;
static inline s32 battle_held(void) { if (D_00428160 != 0) return *(s32 *) ((u8 *) D_00428160 + 0x892C); return 0; }
static inline f32 frame_step(void) { if (D_00428160 != 0) { return *(f32 *) ((u8 *) D_00428160 + 0x8930); } return (D_00428074 != 3) ? 1.0f : 1.2f; }
static inline s32 advance_timer(TimerSlot *o) { if (!battle_held()) { if (o->end != -1.0f) { o->cur += frame_step(); if (!(o->cur < o->end)) { o->fn = 0; return 1; } } func_002112E0(o->id); } return 3; }
s32 func_00262840(u8 *arg0, u8 *arg1)
{
    TimerSlot *o = (TimerSlot *)arg0;
    s32 *q = *((s32 **)(arg1 + 0x2C));
    s32 n = q[0];
    o->id = q[1];
    o->cur = -frame_step();
    o->end = n;
    o->fn = func_00262770;
    return advance_timer(o);
}
