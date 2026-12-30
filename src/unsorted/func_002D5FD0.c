#include "m2c_prelude.h"

void func_002D5E40();
s32 create_ordered_resource_record_for_descriptor();
s32 get_resource_header_entry();
void memset_00125858();
u8 *register_priority_ordered_record();
extern s32 D_0040F8C0[];
extern s32 *D_0040F8E4[];
extern s32 D_0040F910[];
extern s32 *D_0040F970[];
extern s32 *D_0040F974[];
extern s32 D_00412610[];
extern s32 D_004269B8[];
extern s32 D_004346C0[];
extern s32 D_004D27CC[];
extern void func_002D5F30();
extern void func_002D5F20();

void func_002D5FD0(void)
{
  s32 r;
  u8 *v;
  s32 *s;
  r = get_resource_header_entry(D_004D27CC[0], 0x280);
  v = register_priority_ordered_record(0x85000000, D_004269B8, 0, func_002D5F30, func_002D5F20);
  s = (s32 *)(v + 0x30);
  *(s32 *)(v + 0x20) &= ~0x800;
  *(s32 *)(v + 0x20) |= 0x800;
  memset_00125858(s, 0, 0x80);
  s[0] = r;
  D_0040F8E4[0] = D_0040F910;
  D_0040F970[0] = D_004346C0;
  D_0040F974[0] = D_00412610;
  s[1] = create_ordered_resource_record_for_descriptor(D_0040F8C0, 0x02000004, 0);
  func_002D5E40();
}
