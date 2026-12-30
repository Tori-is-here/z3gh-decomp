#include "m2c_prelude.h"

void func_00134600(s32, s32);
void func_002C7F80(void *, s32);
extern void func_002C83D0();
extern void func_002C8220();

typedef struct {
  u8 pad0[0xC];
  s32 unkC;
  s32 unk10;
  s32 unk14;
  f32 unk18;
  f32 unk1C;
} Sub;

void func_002C82D0(u8 *arg0)
{
  Sub *s = (Sub *) (arg0 + 0x30);
  void (*f)();
  if (!((*((u16 *) (arg0 + 0x3A))) & 1))
  {
    func_00134600(0, 0);
  }
  s->unk18 = s->unk18 - s->unk1C;
  if (s->unk18 < 0.0f)
  {
    s->unk18 = 0.0f;
  }
  func_002C7F80(s, 0);
  func_002C7F80(s, 1);
  if (s->unk18 <= 0.0f)
  {
    s->unk18 = 1.0f;
    s->unk14 = s->unk10;
    if (s->unkC == (-1))
    {
      *(void **)(arg0 + 0x1C) = func_002C83D0 == 0 ? 0 : (void *)func_002C83D0;
    }
    else
    {
      *(void **)(arg0 + 0x1C) = func_002C8220 == 0 ? 0 : (void *)func_002C8220;
    }
  }
}
