#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_00148290 (.L001470A8.1). */

M2C_UNK CancelWakeupThread_0010A1B0();
M2C_UNK SleepThread_0010A180();
M2C_UNK forward_dispatch_registered_callback_group_5();
M2C_UNK reset_ee_dma_queue_state();
M2C_UNK run_adxps2_worker_iteration();
M2C_UNK wait_or_read_vif1_gif_busy_flags();
M2C_UNK service_sound_rpc_transfer();
extern f32 D_0042803C;
extern f32 D_00428040;
extern s32 D_00428048;
extern s32 D_0042804C;
extern s8 D_00428068;
extern s8 D_0042806C;
extern s32 D_00428070;
extern s32 D_00428130[2];

void func_00148290(void)
{
  s32 var_a2;
  loop_1:
  D_00428068 = 1;

  if (D_00428048 != 0)
  {
    run_adxps2_worker_iteration();
  }
  else
  {
    CancelWakeupThread_0010A1B0(D_0042804C);
    SleepThread_0010A180();
  }
  if (D_00428068 != 0)
  {
    service_sound_rpc_transfer();
    if (D_00428048 != 0)
    {
      forward_dispatch_registered_callback_group_5();
    }
    goto loop_1;
  }
  if (D_0042806C != 0)
  {
    D_0042806C = 0;
    goto loop_1;
  }
  D_00428040 = (f32) D_00428070 * D_0042803C;
  D_00428070 = 0;
  reset_ee_dma_queue_state(0);
  reset_ee_dma_queue_state(1);
  wait_or_read_vif1_gif_busy_flags(0, 0);
  for (var_a2 = 0; var_a2 < 2; var_a2++)
    D_00428130[var_a2] = -1;

}
