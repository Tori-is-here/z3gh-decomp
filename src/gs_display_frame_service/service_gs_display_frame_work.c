#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of service_gs_display_frame_work (.L00147198.1). */

M2C_UNK func_001872D0();
M2C_UNK forward_dispatch_registered_callback_group_5();
M2C_UNK reset_ee_dma_queue_state();
M2C_UNK wait_or_read_vif1_gif_busy_flags();
M2C_UNK service_sound_rpc_transfer();
M2C_UNK update_primary_sofdec_playback_slot();
extern f32 D_0042803C;
extern f32 D_00428040;
extern s8 D_00428068;
extern s8 D_0042806C;
extern s32 D_00428070;
extern s32 D_00428130[2];

void service_gs_display_frame_work(void)
{
  s32 var_a2;
  f32 tmp;
  loop_1:
  D_00428068 = 1;

  func_001872D0();
  if (D_00428068 != 0)
  {
    service_sound_rpc_transfer();
    forward_dispatch_registered_callback_group_5();
    goto loop_1;
  }
  if (D_0042806C != 0)
  {
    D_0042806C = 0;
    goto loop_1;
  }
  update_primary_sofdec_playback_slot();
  tmp = (f32) D_00428070;
  D_00428040 = tmp * D_0042803C;
  D_00428070 = 0;
  reset_ee_dma_queue_state(0);
  reset_ee_dma_queue_state(1);
  wait_or_read_vif1_gif_busy_flags(0, 0);
  for (var_a2 = 0; var_a2 < 2; var_a2++)
  {
    D_00428130[var_a2] = -1;
  }

}
