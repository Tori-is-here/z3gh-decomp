#include "m2c_prelude.h"

void func_002BD930(void);
s32 func_002C8670(s32, s32, s32);
void func_002F2EC0(void);
u8 *allocate_pool_block(s32, s32, void *, s32);
void memset_00125858(void *, s32, s32);
u8 *register_tcb(void *, s32, s32, s32, s32, void *);
void set_global_flag_001F35C0(void);
extern char D_00426A70[];
extern char D_00426A60[];
extern u8 *g_scene_effect_shared_record_004284F8;
extern void tick_scene_effect_resource_wait_context();

void begin_scene_effect_resource_sequence(s32 arg0)
{
  u8 *t;
  u8 **slot;
  u8 *p;
  u8 *g = g_scene_effect_shared_record_004284F8;
  *(u8 **)(g + 12) = t = register_tcb(tick_scene_effect_resource_wait_context, 0, 0x1001, 8, 2, D_00426A60);
  slot = (u8 **)(t + 0x30);
  *(s32 *)((u8 *)slot + 4) = 0xA;
  *slot = p = allocate_pool_block(0x5C, 0, D_00426A70, 0xBB);
  memset_00125858(p, 0, 0x5C);
  *(s32 *)(p + 0x8) = func_002C8670(0x107C7, 0x2000, 0);
  *(s8 *)(p + 0x4A) = arg0;
  *(s8 *)(p + 0x4C) = 0;
  *(s32 *)(p + 0x54) = -1;
  set_global_flag_001F35C0();
  func_002F2EC0();
  func_002BD930();
}
