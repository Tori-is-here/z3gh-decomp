#include "m2c_prelude.h"

void memset_00125858(void *, s32, s32);
s32 queue_file_read_by_id(s32, s32, s32);
extern s32 D_00410660[];
extern s32 D_00427DD4;
extern s32 D_00427DD8;
extern u8 *g_render_data_base;
extern void *D_00428538;
extern u8 D_0057E870[0x68];

s32 func_002F5C40(void)
{
  u8 *p = D_0057E870;
  s32 ret = 0;
  s32 idx;
  s32 v;
  D_00428538 = p;
  memset_00125858(p, 0, 0x68);
  idx = *(s8 *)(g_render_data_base + 0x8AF6);
  if (D_00427DD4 != -1) {
    v = queue_file_read_by_id(D_00427DD4, 0, 1);
    *(s32 *)(p + 0x5C) = v;
    ret = v;
  }
  if (D_00427DD8 != -1) {
    v = queue_file_read_by_id(D_00427DD8, 0, 1);
    *(s32 *)(p + 0x60) = v;
    ret = v;
  }
  v = D_00410660[idx];
  if (v != -1) {
    v = queue_file_read_by_id(v | 0x10000, 0, 1);
    *(s32 *)(p + 0x64) = v;
    ret = v;
  }
  return ret;
}
