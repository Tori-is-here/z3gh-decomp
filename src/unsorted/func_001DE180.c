#include "m2c_prelude.h"
#include "character_animation_action_abi.h"
M2C_UNK func_0022AA80();
extern s32 g_render_data_base;
typedef struct { s16 x0; s16 x2; s16 x4; s16 pad[2]; s16 best; } Record;
void func_001DE180(void *actor, s32 completion_mode) {
 u8 *arg0 = actor;
 s32 payload[3];
 f32 temp_f1;
 s32 temp_a2, temp_v0;
 s32 index;
 s32 base;
 s32 flag;
 Record *record;
 temp_v0 = *(s32 *)(arg0 + 0x1A28) + *(s32 *)(arg0 + 0x1A24);
 if (temp_v0 > 0) {
  temp_a2 = *(s32 *)(arg0 + 0x1A2C);
  base = g_render_data_base;
  if (*(s8 *)(arg0 + 0x2015))
   index = *(s32 *)(*(u8 **)(arg0 + 0x1358) + 0x1350);
  else index = *(s32 *)(arg0 + 0x1350);
  record = (Record *)((u8 *)(base + index * 0x48) + 0x89BE);
  if (record->best < temp_a2) record->best = temp_a2;
  base = g_render_data_base;
  if (*(s8 *)(arg0 + 0x2015))
   index = *(s32 *)(*(u8 **)(arg0 + 0x1358) + 0x1350);
  else index = *(s32 *)(arg0 + 0x1350);
  *(s16 *)((u8 *)(base + index * 0x48) + 0x89C0) = 0;
  base = g_render_data_base;
  if (*(s8 *)(arg0 + 0x2015))
   index = *(s32 *)(*(u8 **)(arg0 + 0x1358) + 0x1350);
  else index = *(s32 *)(arg0 + 0x1350);
  *(s16 *)((u8 *)(base + index * 0x48) + 0x89BE) = 0;
  base = g_render_data_base;
  if (*(s8 *)(arg0 + 0x2015))
   index = *(s32 *)(*(u8 **)(arg0 + 0x1358) + 0x1350);
  else index = *(s32 *)(arg0 + 0x1350);
  *(s16 *)((u8 *)(base + index * 0x48) + 0x89C2) = 0;
  *(s32 *)(arg0 + 0x1A28) = 0;
  *(s32 *)(arg0 + 0x1A24) = 0;
  *(s32 *)(arg0 + 0x1A2C) = 0;
  *(f32 *)(arg0 + 0x180C) = 60.0f;
 }
 payload[0] = *(s32 *)(*(u8 **)(arg0 + 0x1354) + 0x1350);
 payload[1] = *(s32 *)(arg0 + 0x1350);
 payload[2] = temp_v0;
 func_0022AA80(7, payload);
 temp_f1 = 360.0f * ((f32)*(s32 *)(arg0 + 0x17AC) / 65536.0f);
 if (!(temp_f1 <= 90.0f) && temp_f1 < 270.0f) flag = 1;
 else flag = 0;
 if (!flag) {
  *(s8 *)(arg0 + 0x1964) = 0;
  *(s8 *)(arg0 + 0x1965) = 0;
 }
 if (*(s8 *)(arg0 + 0x1FF8) != -1 && *(s8 *)(arg0 + 0x2009))
  *(f32 *)(arg0 + 0x17C0) = *(f32 *)(arg0 + 0x17C4);
}
