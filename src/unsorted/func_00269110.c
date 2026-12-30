#include "m2c_prelude.h"

M2C_UNK func_00268D60();
#include "selection_menu_task.h"
M2C_UNK func_002BD700();
M2C_UNK func_002C84C0();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();

void func_00269110(u8 *arg0)
{
  f32 temp_f1;
  u8 *temp_a0;
  u8 *temp_s1;
  u8 *temp_v1;
  temp_v1 = *((u8 **) (((s8 *) arg0) + 0x34));
  temp_v1 = ((u8 **) (((s8 *) arg0) + 0x30))[1];
  temp_a0 = temp_v1;
  temp_f1 = (*((f32 *) (((s8 *) temp_a0) + 0x58))) - 0.05f;
  *((f32 *) (((s8 *) temp_a0) + 0x58)) = temp_f1;
  if (!(temp_f1 <= 0.0f))
  {
    func_00268E50((SelectionMenuState *)temp_a0);
    return;
  }
  temp_v1 = *((u8 **) (((s8 *) arg0) + 0x30));
  *((u16 *) (((s8 *) temp_v1) + 0x1C)) = (u16) ((*((u16 *) (((s8 *) temp_v1) + 0x1C))) & 0xFFFE);
  temp_s1 = *((u8 **) (((s8 *) arg0) + 0x34));
  func_00268D60(temp_s1);
  func_002C84C0(*((s32 *) (((s8 *) temp_s1) + 0x64)));
  release_pool_block(temp_s1);
  func_002BD700();
  retire_tcb_record(arg0);
}
