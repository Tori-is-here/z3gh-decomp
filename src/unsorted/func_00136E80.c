#include "m2c_prelude.h"
typedef struct { s128 value; } Quad;
void flush_render_packet_batch(void);
extern f32 D_003A6BE0[], D_003A6BE4[], D_003A6BE8[], D_003A6BEC[];
extern s32 D_00427918;
extern u8 *D_00427EA8, *D_00427EF8, *D_00427EFC, *D_00427F00, *D_00427F0C;
extern s32 D_00427EF0,D_00427EF4,D_00427F08,D_00427F10,D_00427F14,D_00427F18,D_00427F1C;
extern s64 D_00434690[],D_00434698[],D_004346A8[];
extern s8 D_004346A0[],D_004346A1[],D_004346A2[],D_004346A3[];
extern s32 D_004346A4[];
extern f32 D_004346B0[],D_004346B4[],D_004346B8[],D_004346BC[];
void func_00136E80(s32 arg0, s32 arg1, u8 *arg2, s64 arg3)
{
  u8 *p;
  s32 mode;
  s32 initial;
  s64 bits;
  f32 scale;
  if (!arg2)
  {
    initial = arg1 & 0x700;
    if ((initial != 0x400) && (initial != 0x200))
    {
      switch (initial)
      {
        case 0x300:
          arg1 &= ~0x700;
          arg1 |= 0x200;
          break;

        default:
          arg1 &= ~0x700;
          arg1 |= 0x400;
          break;

      }

    }
  }
  D_00427EF4 = arg1;
  flush_render_packet_batch();
  p = D_00427EA8;
  D_00427EF8 = p;
  D_00427F00 = p;
  D_00427EFC = p + 0x10;
  if (D_00427F08)
  {
    *((s32 *) (p + 0)) = 0x10000007;
    if (!D_00427F0C)
    {
      D_00427F0C = D_00427EF8;
    }
  }
  else
  {
    *((s32 *) (p + 0)) = 0x60000007;
  }
  *((s32 *) (p + 4)) = 0;
  *((s32 *) (p + 8)) = 0x11000000;
  *((s32 *) (p + 12)) = 0x13000000;
  *((s32 *) (p + 16)) = 0;
  *((s32 *) (p + 20)) = 0;
  *((s32 *) (p + 24)) = 0;
  *((s32 *) (p + 28)) = 0x50000006;
  *((s64 *) (p + 32)) = 0x1000000000008005LL;
  *((s64 *) (p + 40)) = 14;
  *((s64 *) (p + 48)) = 1;
  *((s64 *) (p + 56)) = 0x46;
  if (arg1 & 0x1000)
  {
    *((s32 *) (p + 64)) = D_00427918 | 1;
  }
  else
  {
    *((s32 *) (p + 64)) = D_00427918;
  }
  *((s64 *) (p + 72)) = 0x47;
  *((s64 *) (p + 80)) = arg3;
  *((s64 *) (p + 88)) = 0x42;
  p = (u8 *) (((s128 *) p) + 6);
  if (arg0)
  {
    bits = 2;
  }
  else
  {
    bits = 1;
  }
  if (arg1 & 0x20)
  {
    bits |= 0x10;
  }
  if (arg1 & 0x10)
  {
    bits |= 8;
  }
  if (arg1 & 0x800)
  {
    bits |= 0x40;
  }
  if (arg1 & 0x8000)
  {
    bits |= 0x20;
  }
  *D_00434690 = bits;
  *D_00434698 = 0;
  *((s128 *) p) = *((s128 *) D_00434690);
  scale = 255.0f;
  if (((u32) arg1) & 0x20U)
  {
    scale = 128.0f;
  }
  mode = arg1 & 0x700;
  switch (mode)
  {
    case 0x300:
    {
      u8 *dst = (u8 *) D_004346B0;
      u8 *src = (u8 *) D_003A6BE0;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg2)
lqc2 vf2, 0(src)
vmul.xyzw vf1, vf1, vf2
sqc2 vf1, 0(dst)
}
      *D_004346B0 *= scale;
      *D_004346B4 *= scale;
      *D_004346B8 *= scale;
      *D_004346BC *= 128.0f;
      break;
    }

    case 0x200:
      *D_004346B0 = (*D_003A6BE0) * scale;
      *D_004346B4 = (*D_003A6BE4) * scale;
      *D_004346B8 = (*D_003A6BE8) * scale;
      *D_004346BC = 128.0f * (*D_003A6BEC);
      break;

    case 0:

    case 0x400:
      *D_004346B0 = scale;
      *D_004346B4 = scale;
      *D_004346B8 = scale;
      *D_004346BC = 128.0f;
      break;

    default:
      *D_004346B0 = (*((f32 *) (arg2 + 0))) * scale;
      *D_004346B4 = (*((f32 *) (arg2 + 4))) * scale;
      *D_004346B8 = (*((f32 *) (arg2 + 8))) * scale;
      *D_004346BC = 128.0f * (*((f32 *) (arg2 + 12)));
      break;

  }

  {
    u8 *src = (u8 *) D_004346B0;
    /* VU0 macro code */
asm volatile {
lqc2 vf22, 0(src)
}
  }
  *D_004346A0 = (s8) (*D_004346B0);
  *D_004346A1 = (s8) (*D_004346B4);
  *D_004346A2 = (s8) (*D_004346B8);
  *D_004346A3 = (s8) (*D_004346BC);
  *D_004346A4 = 1;
  *D_004346A8 = 1;
  *((Quad *) (p + 16)) = *((Quad *) D_004346A0);
  p = (u8 *) (((s128 *) p) + 2);
  D_00427EF0 = 2;
  D_00427F10 = 7;
  D_00427F14 = 6;
  D_00427F18 = 5;
  D_00427F1C = arg0;
  D_00427EA8 = p;
}
