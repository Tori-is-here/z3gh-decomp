#include "m2c_prelude.h"

void func_00228E60(void *);
u32 func_00229210(void);
void func_00229640(void *);
extern u8 *D_00427A04;
extern f32 D_00428304;
extern s32 D_00541870[];
extern s8 D_00541876[];
extern s32 D_00541880[];
typedef void (*TaskCallback)(u8 *);
extern void func_00227350(u8 *);
extern void func_00223170(u8 *);

typedef struct {
  u8 *child;
  s32 x4;
  u8 pad8[2];
  s16 selector;
  u8 padc[0x10];
  f32 t1c;
  f32 t20;
  u8 pad24[4];
  s32 state;
  f32 t2c;
} S;

void func_00226910(u8 *arg0)
{
  u8 *g = D_00427A04;
  S *s = (S *) (arg0 + 0x30);
  f32 t;
  func_00228E60(s);
  if ((*((s32 *) (g + 0x10B0))) & 2)
  {
    u8 *g2 = D_00427A04;
    switch (s->state)
    {
      case 0:
        t = s->t2c + D_00428304;
        s->t2c = t;
        if (!(t < 8.0f))
      {
        s->state = 1;
      }
        break;

      case 1:
        break;

      case 2:
        t = s->t2c + D_00428304;
        s->t2c = t;
        if (!(t < 8.0f))
      {
        *((s32 *) (g2 + 0x10B0)) &= ~2;
      }
        break;

    }

    s->t20 = s->t20 + D_00428304;
  }
  else
  {
    func_00229640(D_00541870);
    func_00229210();
    if ((*D_00541880) == 0)
    {
      if ((*D_00541876) != 0)
      {
        s->t20 = s->t20 + D_00428304;
      }
      else
      {
        s->t20 = 0.0f;
      }
      return;
    }
  }
  t = s->t1c + D_00428304;
  s->t1c = t;
  if (!(t < 8.0f))
  {
    u8 *child;
    s->x4 = 1;
    s->t1c = 0.0f;
    s->selector = 0;
    *(TaskCallback *)(arg0 + 0x1C) = func_00227350 == 0 ? (TaskCallback)0 : func_00227350;
    child = s->child;
    *(TaskCallback *)(child + 0x1C) = func_00223170 == 0 ? (TaskCallback)0 : func_00223170;
  }
}
