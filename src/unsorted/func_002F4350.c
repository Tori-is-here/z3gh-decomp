#include "m2c_prelude.h"

M2C_UNK begin_fade_decrement();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
s32 register_tcb();
M2C_UNK set_global_flag_001F35C0();
extern s32 g_mode_reset_word_00428530;
extern char D_00426ED0[];
extern void func_002F42C0();

void func_002F4350(void)
{
  g_mode_reset_word_00428530 = register_tcb(&func_002F42C0, 0, 0x1000, 0x200, 1, D_00426ED0);
  set_global_flag_001F35C0();
  call_sif_rpc_operation_0x21(-1);
  call_sif_rpc_operation_0x14(0);
  cleanup_audio_routes(-1);
  begin_fade_decrement(-1, 0);
}
