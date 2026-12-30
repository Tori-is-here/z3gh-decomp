#include "m2c_prelude.h"

/* Prepare a render packet and publish its updated cursor and state. */

extern void flush_render_packet_batch(void);
typedef struct RenderResourceState {
    u8 reserved_00[0x14];
    u32 upload_primary;
    u32 upload_cached;
    s32 flags;
    u8 reserved_20[8];
    u32 upload_palette;
} RenderResourceState;
extern u32 get_or_update_render_resource_state(u32, s32, s32, s32, RenderResourceState **, void *);
extern f32 D_003A6BE0[];
extern f32 D_003A6BE4[];
extern f32 D_003A6BE8[];
extern f32 D_003A6BEC[];
extern s32 D_00427918;
extern u8 *D_00427EA8;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_00427EF0;
extern s32 D_00427EF4;
extern u32 D_00427EF8;
extern u8 *D_00427EFC;
extern s16 *D_00427F00;
extern s32 D_00427F08;
extern s32 D_00427F0C;
extern s32 D_00427F10;
extern s32 D_00427F14;
extern s32 D_00427F18;
extern s32 D_00427F1C;
typedef struct RenderQuad { u128 words; } RenderQuad;
extern s64 D_00434690[];
extern s64 D_00434698[];
extern s8 D_004346A0[];
extern s8 D_004346A1[];
extern s8 D_004346A2[];
extern s8 D_004346A3[];
extern f32 D_004346A4[];
extern s64 D_004346A8[];
extern f32 D_004346B0[];
extern f32 D_004346B4[];
extern f32 D_004346B8[];
extern f32 D_004346BC[];

void func_00137320(s32 arg0, s32 var_s3, f32 *var_s2, s32 arg3, u64 arg4, u64 arg5)
{
  RenderResourceState *sp9C;

  f32 var_f1;
  s32 temp_a0;
  s32 temp_v0;
  u8 *var_s1;
  s32 var_s0;

  s64 var_a0;

  var_s0 = 0;
  if (var_s2 == 0)
  {
    var_s2 = D_004346B0;
    switch (var_s3 & 0x700)
    {
      case 0x200:
      case 0x400:
        break;
      case 0x300:
        var_s3 &= ~0x700;
        var_s3 |= 0x200;
        break;
      default:
        var_s3 &= ~0x700;
        var_s3 |= 0x400;
        break;
    }
  }
  D_00427EF4 = var_s3;
  flush_render_packet_batch();
  var_s1 = D_00427EA8;
  D_00427EF8 = (u32)var_s1;
  if (arg3 >= 0)
  {
    temp_v0 = get_or_update_render_resource_state(g_mode_render_context_reset_word_00427EB8, arg3, 0, 1, &sp9C, 0);
    if (temp_v0 & 2)
    {
      *((s32 *) (((s8 *) var_s1) + 0)) = 0x50000000;
      *(u32 *)(var_s1 + 4) = sp9C->upload_palette;
      *((s32 *) (((s8 *) var_s1) + 8)) = 0;
      *((s32 *) (((s8 *) var_s1) + 0xC)) = 0;
      var_s1 += 0x10;
    }
    if (temp_v0 & 1)
    {
      *((s32 *) (((s8 *) var_s1) + 0)) = 0x50000000;
      *(u32 *)(var_s1 + 4) = sp9C->upload_primary;
      *((s32 *) (((s8 *) var_s1) + 8)) = 0;
      *((s32 *) (((s8 *) var_s1) + 0xC)) = 0;
    }
    else
    {
      *((s32 *) (((s8 *) var_s1) + 0)) = 0x50000000;
      *(u32 *)(var_s1 + 4) = sp9C->upload_cached;
      *((s32 *) (((s8 *) var_s1) + 8)) = 0;
      *((s32 *) (((s8 *) var_s1) + 0xC)) = 0;
    }
    var_s1 += 0x10;
    if (sp9C->flags & (s32)0x80000000u)
    {
      var_s0 = 1;
    }
  }
  D_00427F00 = (s16 *)var_s1;
  D_00427EFC = var_s1;
  if (D_00427F08 != 0)
  {
    *((s32 *) (((s8 *) var_s1) + 0)) = 0x10000007;
    if (D_00427F0C == 0)
    {
      D_00427F0C = D_00427EF8;
    }
  }
  else
  {
    *((s32 *) (((s8 *) var_s1) + 0)) = 0x60000007;
  }
  *((s32 *) (((s8 *) var_s1) + 4)) = 0;
  *((s32 *) (((s8 *) var_s1) + 8)) = 0;
  *(u32 *)(var_s1 + 0xC) = 0x50000007;
  *(u64 *)(var_s1 + 0x10) = 0x1000000000008006ULL;
  *((s64 *) (((s8 *) var_s1) + 0x18)) = 0xE;
  *((s64 *) (((s8 *) var_s1) + 0x20)) = 1;
  *((s64 *) (((s8 *) var_s1) + 0x28)) = 0x46;

  if (var_s3 & 0x1000)
  {
    *((s32 *) (((s8 *) var_s1) + 0x30)) = (s32) (D_00427918 | 1);
  }
  else
  {
    *((s32 *) (((s8 *) var_s1) + 0x30)) = (s32) D_00427918;
  }
  *(u64 *)(var_s1 + 0x40) = arg4;
  *(u64 *)(var_s1 + 0x50) = arg5;
  if (var_s0 == 0)
  {
    *((s64 *) (((s8 *) var_s1) + 0x38)) = 0x47;
    *((s64 *) (((s8 *) var_s1) + 0x48)) = 0x42;
    *((s64 *) (((s8 *) var_s1) + 0x58)) = 8;
  }
  else
  {
    *((s64 *) (((s8 *) var_s1) + 0x38)) = 0x48;
    *((s64 *) (((s8 *) var_s1) + 0x48)) = 0x43;
    *((s64 *) (((s8 *) var_s1) + 0x58)) = 9;
  }
  var_s1 = (u8 *)((u32)var_s1 + 0x60);
  switch (arg0)
  {
    case 1:
      var_a0 = 4;
      break;

    case 2:
      var_a0 = 5;
      break;

    default:
    case 0:
      var_a0 = 3;
      break;

  }

  if (var_s3 & 0x10)
  {
    var_a0 |= 8;
  }
  if (var_s3 & 0x20)
  {
    var_a0 |= 0x10;
  }
  if (var_s3 & 0x800)
  {
    var_a0 |= 0x40;
  }
  if (var_s3 & 0x40000000)
  {
    var_a0 |= 0x100;
  }
  if (var_s3 & 0x8000)
  {
    var_a0 |= 0x20;
  }

  if (var_s0 != 0)
  {
    var_a0 |= 0x200;
  }
  *D_00434690 = (s64)var_a0;
  *D_00434698 = 0;
  *(u128 *)var_s1 = *(const u128 *)D_00434690;
  if ((u32)var_s3 & 0x20u)
  {
    var_f1 = 128.0f;
  }
  else
  {
    var_f1 = 255.0f;
  }
  temp_a0 = var_s3 & 0x700;
  switch (temp_a0)
  {
    case 0x300:
    {
      u8 *vu_ptr1 = (u8 *) (&(*D_004346B0));
      u8 *vu_ptr0 = (u8 *) (&(*D_003A6BE0));
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(var_s2)
lqc2 vf2, 0(vu_ptr0)
vmul.xyzw vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr1)
}
    }
      *D_004346B0 *= var_f1;
      *D_004346B4 *= var_f1;
      *D_004346B8 *= var_f1;
      var_f1 = 128.0f;
      *D_004346BC *= var_f1;
      break;

    case 0x200:
      *D_004346B0 = (*D_003A6BE0) * var_f1;
      *D_004346B4 = (*D_003A6BE4) * var_f1;
      *D_004346B8 = (*D_003A6BE8) * var_f1;
      *D_004346BC = 128.0f * (*D_003A6BEC);
      break;

    case 0x0:
    case 0x400:
      *D_004346B0 = var_f1;
      *D_004346B4 = var_f1;
      *D_004346B8 = var_f1;
      *D_004346BC = 128.0f;
      break;

    default:
      *D_004346B0 = var_s2[0] * var_f1;
      *D_004346B4 = var_s2[1] * var_f1;
      *D_004346B8 = var_s2[2] * var_f1;
      *D_004346BC = 128.0f * var_s2[3];
      break;

  }

  {
    u8 *vu_ptr0 = (u8 *) (&(*D_004346B0));
    /* VU0 macro code */
asm volatile {
lqc2 vf22, 0(vu_ptr0)
}
  }
  *D_004346A0 = (s8) (*D_004346B0);
  *D_004346A1 = (s8) (*D_004346B4);
  *D_004346A2 = (s8) (*D_004346B8);
  *D_004346A3 = (s8) (*D_004346BC);
  *D_004346A4 = 1.0f;
  *D_004346A8 = 1;
  *(RenderQuad *)(var_s1 + 0x10) = *(const RenderQuad *)D_004346A0;
  var_s1 += 0x20;
  D_00427EF0 = 6;
  D_00427F10 = 7;
  D_00427F14 = 7;
  D_00427F18 = 6;
  D_00427F1C = arg0;
  D_00427EA8 = var_s1;
}
