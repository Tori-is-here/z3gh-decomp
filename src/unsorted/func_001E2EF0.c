#include "m2c_prelude.h"

void func_0022AA80(s32, void *);
void func_002481B0(s32, void *);
void func_0024B410(void *);
s32 count_character_animation_selector_matches(s32, s32);
void select_character_animation_variant(void *arg0, s32 arg1);

typedef struct { u8 pad[0x20]; s32 a; s32 pad2; s16 b; u8 pad3[0x16]; } SA;
typedef struct { s32 a; s32 b; s32 c; s32 d; } SB;
typedef struct { s32 a; s32 b; s32 c; s32 d; } SC;
typedef struct { s8 a; s8 v; u8 pad2[18]; } SE;

void func_001E2EF0(u8 *p)
{
  SC sc;
  SB sb;
  SA sa;
  f32 f;
  if (*(s32 *)(p + 0x1CFC) == 0x2A)
  {
    *(s32 *)(p + 0x1A4C) = 0;
    *(s32 *)(p + 0x1A50) = 0;
    if (*(s32 *)(p + 0x1DB8) != 0)
    {
      select_character_animation_variant(p + 0x650, 0);
      sb.a = *(s32 *)(p + 0x1350);
      sb.b = 0;
      if (**(s16 **)(p + 0xBB0) != 0 && count_character_animation_selector_matches(0, 0x1B) > 0)
        f = 0.0f;
      else
        f = (f32)(((SE *)(*(u8 **)(p + 0x1CF8) + 0xDC))[*(s32 *)(p + 0xBA4)].v * 1000);
      sb.c = f;
      func_0022AA80(8, &sb);
      sa.a = *(s32 *)(p + 0x1350);
      sa.b = *(s32 *)(p + 0xBA4);
      func_002481B0(1, &sa);
    }
    func_0024B410(p);
    sc.a = *(s32 *)(p + 0x1350);
    sc.b = 0;
    func_0022AA80(0x33, &sc);
  }
}
