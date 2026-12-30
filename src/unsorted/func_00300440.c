#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*FrameCallback)(tcb_record *);

u8 * allocate_pool_block();
M2C_UNK memcpy_001256A0();
M2C_UNK memset_00125858();
tcb_record *register_tcb(FrameCallback, FrameCallback, u32, u32, u32, const char *);
extern M2C_UNK D_00427090[];
extern const char D_00427078[];
extern u8 *D_00428550;
extern void func_00300030(tcb_record *);

void func_00300440(s32 arg0, unsigned short arg1)
{
  s32 var_a1;
  u8 *temp_s1;
  s8 *new_var;
  tcb_record *temp_v0;
  u8 *temp_v0_2;
  u8 *var_a0;
  temp_s1 = D_00428550;
  temp_v0 = *((tcb_record **) (temp_s1 + 0x10)) = register_tcb(&func_00300030, 0, arg1 & 0xFFFF, 8, 2, D_00427078);
  *((u8 **) (((s8 *) temp_v0) + 0x30)) = (temp_v0_2 = allocate_pool_block(0x110, 0, &(*D_00427090), 0x84));
  memset_00125858(temp_v0_2, 0, 0x110);
  var_a1 = 0;
  var_a0 = temp_v0_2;
  do
  {
    *((u16 *) (((s8 *) var_a0) + 0xC6)) = 0xFFFF;
    *((u16 *) (((s8 *) var_a0) + 0xC8)) = 0xFFFF;
    var_a1 += 6;
    *((u16 *) (((s8 *) var_a0) + 0xCA)) = 0xFFFF;
    *((u16 *) (((s8 *) var_a0) + 0xCC)) = 0xFFFF;
    *((u16 *) (((s8 *) var_a0) + 0xCE)) = 0xFFFF;
    *((u16 *) (((s8 *) var_a0) + 0xD0)) = 0xFFFF;
    var_a0 += 0xC;
  }
  while (var_a1 < 0x24);
  memcpy_001256A0(temp_v0_2 + 0x94, arg0, 0x2A);
}
