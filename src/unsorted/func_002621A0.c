#include "m2c_prelude.h"

void func_00211140(s8 a, s32 b);
void func_00211510(s8 a, f32 b);
void func_002115D0(s8 a, s32 b, s32 c);
extern s8 D_00428074;
extern u8 *D_00428160;
extern void func_002620D0();

typedef struct {
  u8 pad0[0x10];
  void *fn;
  u8 pad14[0x2A - 0x14];
  s8 id;
  u8 pad2b;
  f32 cur;
  f32 end;
} Obj;

static inline f32 GetScale(void)
{
  if (D_00428160 != 0) {
    return *(f32 *)(D_00428160 + 0x88F0);
  }
  return D_00428074 != 3 ? 1.0f : 1.2f;
}

typedef struct { u8 pad[0x10]; void *fn; u8 pad14[0x16]; s8 id; f32 cur; f32 end; } TimerSlot;
static inline s32 battle_held(void) { if (D_00428160 != 0) return *(s32 *) ((u8 *) D_00428160 + 0x892C); return 0; }
static inline f32 frame_step(void) { if (D_00428160 != 0) { return *(f32 *) ((u8 *) D_00428160 + 0x8930); } return (D_00428074 != 3) ? 1.0f : 1.2f; }
static inline s32 advance_timer(TimerSlot *o) { if (!battle_held()) { if (o->end != -1.0f) { o->cur += frame_step(); if (!(o->cur < o->end)) { o->fn = 0; return 1; } } func_00211140(o->id, 1); } return 3; }
s32 func_002621A0(Obj *arg0, u8 *arg1)
{
    TimerSlot *o = (TimerSlot *)arg0;
    s32 *q = *((s32 **)(arg1 + 0x2C));
    s32 m = q[1];
    s32 n = q[0];
    o->id = q[2];
    o->cur = -frame_step();
    o->end = n;
    o->fn = func_002620D0;
    func_002115D0(o->id, m, n);
    func_00211510(o->id, 0.0f);
    return advance_timer(o);
}
