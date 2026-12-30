#include "m2c_prelude.h"

void flush_render_packet_batch(void);
typedef struct CachedRenderSlot {
 u8 reserved_00[0x14]; u32 upload_primary, upload_cached, flags;
 u8 reserved_20[3]; s8 state; u32 extension_address, extension_cache; u8 reserved_2c[0x14];
} CachedRenderSlot;
typedef struct RenderExtensionPacket RenderExtensionPacket;
s32 get_or_update_render_resource_state(u32, s32, s32, s32, CachedRenderSlot **, RenderExtensionPacket *);
extern f32 D_003A6BE0[];
extern f32 D_003A6BE4[];
extern f32 D_003A6BE8[];
extern f32 D_003A6BEC[];
extern s32 D_00427918;
extern u8 *D_00427EA8;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_00427EF0;
extern s32 D_00427EF4;
extern u8 *D_00427EF8;
extern u8 *D_00427EFC;
extern u8 *D_00427F00;
extern s32 D_00427F08;
extern u8 *D_00427F0C;
extern s32 D_00427F10;
extern s32 D_00427F14;
extern s32 D_00427F18;
extern s32 D_00427F1C;
typedef union {
  s128 packet;
  u64 words[2];
} RenderHeaderPacket;
extern RenderHeaderPacket D_00434690[];
extern s64 D_00434698[];
typedef union {
  s128 packet;
  struct { u8 color[4]; f32 normalizer; u64 value; } fields;
} RenderColorPacket;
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

void func_00137930(s32 arg0, f32 *arg1, s32 arg2, u64 arg3, u64 packet_arg)
{
  CachedRenderSlot *sp8C;
  f32 var_f1;
  s32 temp_v0;
  s32 temp_v1;
  u8 *var_s1;
  s32 var_s0;
  s32 shade_mode;
  s64 packet_flags;
  var_s0 = 0;
  if (arg1 == ((void *) 0))
  {
    arg1 = &(*D_004346B0);
    switch ((u32)arg0 & 0x700u)
    {
      case 0x200:

      case 0x400:
        break;

      case 0x300:
        arg0 = arg0 & (~0x700);
        arg0 = arg0 | 0x200;
        break;

      default:
        arg0 = arg0 & (~0x700);
        arg0 = arg0 | 0x400;
        break;

    }

  }
  D_00427EF4 = arg0;
  flush_render_packet_batch();
  var_s1 = D_00427EA8;
  D_00427EF8 = var_s1;
  sp8C = (void *) 0;
  if (arg2 >= 0)
  {
    temp_v0 = get_or_update_render_resource_state(g_mode_render_context_reset_word_00427EB8, arg2, 0, 1, &sp8C, 0);
    if (temp_v0 & 2)
    {
      *((s32 *) (((s8 *) var_s1) + 0)) = 0x50000000;
      *((s32 *) (((s8 *) var_s1) + 4)) = sp8C->extension_cache;
      *((s32 *) (((s8 *) var_s1) + 8)) = 0;
      *((s32 *) (((s8 *) var_s1) + 0xC)) = 0;
      var_s1 += 0x10;
    }
    if (temp_v0 & 1)
    {
      *((s32 *) (((s8 *) var_s1) + 0)) = 0x50000000;
      *(u32 *) (var_s1 + 4) = sp8C->upload_primary;
      *((s32 *) (((s8 *) var_s1) + 8)) = 0;
      *((s32 *) (((s8 *) var_s1) + 0xC)) = 0;
    }
    else
    {
      *((s32 *) (((s8 *) var_s1) + 0)) = 0x50000000;
      *(u32 *) (var_s1 + 4) = sp8C->upload_cached;
      *((s32 *) (((s8 *) var_s1) + 8)) = 0;
      *((s32 *) (((s8 *) var_s1) + 0xC)) = 0;
    }
    var_s1 += 0x10;
  }
  D_00427F00 = var_s1;
  D_00427EFC = var_s1;
  if (D_00427F08 != 0)
  {
    *((s32 *)var_s1) = 0x10000007;
    if (D_00427F0C == ((void *) 0))
    {
      D_00427F0C = D_00427EF8;
    }
  }
  else
  {
    *((s32 *)var_s1) = 0x60000007;
  }
  *((s32 *) (((s8 *) var_s1) + 4)) = 0;
  *((s32 *) (((s8 *) var_s1) + 8)) = 0;
  *(u32 *)(var_s1+0xC) = 0x50000007;
  *((s64 *) (((s8 *) var_s1) + 0x10)) = (s64)0x1000000000008006ULL;
  *((s64 *) (((s8 *) var_s1) + 0x18)) = 0xE;
  *((s64 *) (((s8 *) var_s1) + 0x20)) = 1;
  *((s64 *) (((s8 *) var_s1) + 0x28)) = 0x46;
  if (arg0 & 0x1000)
  {
    *((s32 *) (((s8 *) var_s1) + 0x30)) = (s32) (D_00427918 | 1);
  }
  else
  {
    *((s32 *) (((s8 *) var_s1) + 0x30)) = (s32) D_00427918;
  }
  *(u64 *) (var_s1 + 0x40) = arg3;
  *((u64 *) (var_s1 + 0x50)) = packet_arg;
  if (sp8C != 0)
  {
    if (sp8C->flags & 0x80000000U)
    {
      var_s0 = 1;
    }
  }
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
  var_s1 = (u8 *) (&((RenderHeaderPacket *) var_s1)[6]);
  packet_flags = 6;
  shade_mode = arg0 & 0x20;
  if (shade_mode != 0)
  {
    packet_flags |= 0x10;
  }
  if (arg0 & 0x800)
  {
    packet_flags |= 0x40;
  }
  if (arg0 & 0x40000000)
  {
    packet_flags |= 0x100;
  }
  if (arg0 & 0x8000)
  {
    packet_flags |= 0x20;
  }
  if (var_s0 != 0)
  {
    packet_flags |= 0x200;
  }
  D_00434690[0].words[0] = packet_flags;
  D_00434690[0].words[1] = 0;
  *(s128 *) var_s1 = D_00434690[0].packet;
  var_f1 = 255.0f;
  if (((u32) arg0 & 0x20U) != 0)
  {
    var_f1 = 128.0f;
  }
  temp_v1 = arg0 & 0x700;
  switch (temp_v1)
  {
    case 0x0:

    case 0x400:
      *D_004346B0 = var_f1;
      *D_004346B4 = var_f1;
      *D_004346B8 = var_f1;
      *D_004346BC = 128.0f;
      break;

    case 0x300:
    {
      u8 *vu_ptr1 = (u8 *) (&(*D_004346B0));
      u8 *vu_ptr0 = (u8 *) (&(*D_003A6BE0));
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg1)
lqc2 vf2, 0(vu_ptr0)
vmul.xyzw vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr1)
}
    }
      *D_004346B0 *= var_f1;
      *D_004346B4 *= var_f1;
      *D_004346B8 *= var_f1;
      *D_004346BC *= 128.0f;
      break;

    case 0x200:
      *D_004346B0 = (*D_003A6BE0) * var_f1;
      *D_004346B4 = (*D_003A6BE4) * var_f1;
      *D_004346B8 = (*D_003A6BE8) * var_f1;
      *D_004346BC = 128.0f * (*D_003A6BEC);
      break;

    default:
      *D_004346B0 = (*((f32 *) (((s8 *) arg1) + 0))) * var_f1;
      *D_004346B4 = (*((f32 *) (((s8 *) arg1) + 4))) * var_f1;
      *D_004346B8 = (*((f32 *) (((s8 *) arg1) + 8))) * var_f1;
      *D_004346BC = 128.0f * arg1[3];
      break;

  }

  {
    u8 *vu_ptr0 = (u8 *) (&(*D_004346B0));
    /* VU0 macro code */
asm volatile {
lqc2 vf22, 0(vu_ptr0)
}
  }
  *D_004346A0 = (s8) *D_004346B0;
  *D_004346A1 = (s8) *D_004346B4;
  *D_004346A2 = (s8) *D_004346B8;
  *D_004346A3 = (s8) *D_004346BC;
  *D_004346A4 = 1.0f;
  *D_004346A8 = 1;
  *(RenderColorPacket *)(var_s1 + 0x10) = *(const RenderColorPacket *)D_004346A0;
  var_s1 += 0x20;
  D_00427EF0 = 4;
  D_00427F10 = 7;
  D_00427F14 = 7;
  D_00427F18 = 6;
  D_00427F1C = 0;
  D_00427EA8 = var_s1;
}
