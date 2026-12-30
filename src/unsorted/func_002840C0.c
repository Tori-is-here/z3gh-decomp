#include "m2c_prelude.h"
void func_00145040(s32,s32,s32,s32);
void func_00145200(s32,s32,f32);
void func_0026D1F0(void);
s64 func_00282AE0(void *);
s64 func_00282AF0(void *);
void func_00282B00(void *,s32);
void func_00282B60(void *);
void func_00283A90(void *);
void func_002C1460(void);
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern f32 D_004960D0[];
extern void func_002849B0(void);
static inline void reset(u8 **r, volatile u8 *sub) {
 func_00283A90(r);
 *(f32 *)((u8 *)r+0x40)=60.0f;
 switch (*(s8 *)(sub+4)) {
 case 0: func_0026D1F0(); break;
 case 1: func_002C1460(); break;
 }
}
void func_002840C0(u8 *arg0)
{
  s32 i;
  u8 **p = *((u8 ***) (arg0 + 0x38));
  u8 *new_var;
  int new_var2;
  u8 **q;
  u8 **r;
  u8 *state;
  u8 *sub;
  u16 flags;
  u8 bits;
  void (*callback)(void);
  s32 result;
  flags = D_0058664E[0] | D_00586706[0];
  if (((s8) func_00282AF0(p[0])) == 4 && ((flags & 0xFFFF) & 0x1000))
  {
    func_00145200(0, 0, *D_004960D0);
    if (!((*D_004960D0) <= 0.0f))
    {
      func_00145040(0, 0, 5, 0);
    }
    i = 0;
    q = p;
    do
    {
      func_00282B60(*q);
      i++;
      q++;
    }
    while (i < 2);
    new_var = arg0 + 0x30;
    r = *((u8 ***) (arg0 + 0x38));
    sub = new_var;
    reset(r, sub);
    callback = func_002849B0;
    if (callback == 0)
    {
      callback = (void (*)(void)) 0;
    }
    else
    {
      callback = func_002849B0;
    }
    *((void (**)(void)) (arg0 + 0x1C)) = callback;
  }
  if (((s8) func_00282AE0(p[0])) == 1)
  {
    state = *((u8 **) (p[1] + 0x30));
    bits = state[6];
    if (bits & 8)
    {
      state[6] = bits & 0xF7;
      func_00282B00(p[1], 4);
    }
    if ((((s8) func_00282AF0(p[1])) == 4) && ((flags & 0xFFFF) & 0x1000))
    {
      func_00145200(0, 0, *D_004960D0);
      if (!((*D_004960D0) <= 0.0f))
      {
        func_00145040(0, 0, 5, 0);
      }
      state[6] |= 8;
      func_00282B00(p[0], 4);
    }
  }
}
