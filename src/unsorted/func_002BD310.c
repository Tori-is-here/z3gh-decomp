#include "m2c_prelude.h"
typedef struct Obj_002B5620_a0 Obj_002B5620_a0;
typedef struct Obj_002B5B30_a0 Obj_002B5B30_a0;
typedef struct RenderNode RenderNode;
typedef struct RenderNode_28 RenderNode_28;
typedef struct RenderNode_2C RenderNode_2C;
typedef struct RenderNode_30 RenderNode_30;

/* 0x10 bytes; used by 2 functions; e.g. arg:002B5620:arg0, arg:002B5B30:arg0>0x30, arg:002B5CB0:arg0>0x30 */
struct Obj_002B5620_a0 {
    f32 unk_0; /* 0x0 */
    f32 unk_4; /* 0x4 */
    u8 pad_8[0x4];
    RenderNode * unk_C; /* 0xc */
};
typedef char dbz_size_check_Obj_002B5620_a0[1 - 2 * (sizeof(Obj_002B5620_a0) != 0x10)];

/* 0x34 bytes; used by 1 functions; e.g. arg:002B5B30:arg0 */
struct Obj_002B5B30_a0 {
    u8 pad_0[0x1c];
    s8 * unk_1C; /* 0x1c */
    u8 pad_20[0x10];
    Obj_002B5620_a0 * unk_30; /* 0x30 */
};
typedef char dbz_size_check_Obj_002B5B30_a0[1 - 2 * (sizeof(Obj_002B5B30_a0) != 0x34)];

/* 0x34 bytes; used by 18 functions; e.g. arg:0021BEA0:arg0, arg:0022C560:arg0, arg:00259CC0:arg0 */
struct RenderNode {
    s8 * unk_0; /* 0x0 */
    u8 pad_4[0x4];
    s32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    f32 unk_10; /* 0x10 */
    u8 pad_14[0x14];
    RenderNode_28 * unk_28; /* 0x28 */
    RenderNode_2C * unk_2C; /* 0x2c */
    RenderNode_30 * unk_30; /* 0x30 */
};
typedef char dbz_size_check_RenderNode[1 - 2 * (sizeof(RenderNode) != 0x34)];


/* Warning: missing "jr $ra" in last block of func_002BD310 (.L002B5C80). */

M2C_UNK func_00145040();
void func_00145200(s32, s32, f32);
M2C_UNK func_002BCB20();
M2C_UNK func_002BCD40();
M2C_UNK func_002BD060();
RenderNode * build_render_node_from_source(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *g_mode_reset_word_004284D4;
extern f32 D_004960D0[];
extern void func_002BD230();

void func_002BD310(Obj_002B5B30_a0 *arg0)
{
  Obj_002B5620_a0 *temp_s0;
  RenderNode *temp_a0_2;
  f32 temp_f1;
  f32 temp_f1_2;
  s32 temp_a0;
  s8 *var_v0;
  u16 temp_v1;
  u8 *temp_s2;
  temp_s2 = g_mode_reset_word_004284D4;
  temp_s0 = arg0->unk_30;
  temp_a0 = *((s32 *) (((s8 *) temp_s2) + 0x18));
  D_004282F8 = temp_a0;
  D_00428300 = 0xFF00;
  D_004282FC = 0;
  set_resource_translation_context(temp_a0, 0xFF00);
  g_mode_render_context_reset_word_00427EB8 = 0;
  if ((*((u16 *) (((s8 *) temp_s2) + 0x2C))) & 1)
  {
    func_00145200(0, 0, *D_004960D0);
    if (!((*D_004960D0) <= 0.0f))
    {
      func_00145040(0, 0, 0x16, 0);
    }
    temp_a0_2 = temp_s0->unk_C;
    if (temp_a0_2 != ((void *) 0))
    {
      collect_render_node_graph(temp_a0_2, 1);
    }
    temp_s0->unk_C = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s2 + 0x14))) + 0x14))) + 4)), 0.0f);
    var_v0 = (s8 *) (&func_002BD230);
    arg0->unk_1C = var_v0 == 0 ? 0 : var_v0;
  }
  else
  {
    temp_v1 = *((u16 *) (((s8 *) temp_s2) + 0x2E));
    if (temp_v1 & 0x50)
    {
      if (temp_v1 & 0x10)
      {
        temp_f1 = temp_s0->unk_0 - 4.0f;
        temp_s0->unk_0 = temp_f1;
        if (temp_f1 < 0.0f)
        {
          temp_s0->unk_0 = 0.0f;
        }
      }
      else
      {
        temp_s0->unk_0 += 4.0f;
        temp_f1_2 = temp_s0->unk_4;
        if (!(temp_s0->unk_0 <= temp_f1_2))
        {
          temp_s0->unk_0 = temp_f1_2;
        }
      }
    }
  }
  func_002BD060(temp_s0);
  func_002BCD40(temp_s0);
  func_002BCB20();
}
