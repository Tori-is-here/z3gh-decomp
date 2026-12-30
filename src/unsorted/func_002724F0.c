#include "m2c_prelude.h"

M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
M2C_UNK memset_00125858();
s32 register_tcb();
M2C_UNK set_global_flag_001F35C0();
extern void *D_0042838C;
extern char D_00422A38[];
extern void func_00271240();

void func_002724F0(void)
{
  *((s32 *) (((s8 *) D_0042838C) + 0x18)) = register_tcb(&func_00271240, 0, 0x3100, 0x200, 1, D_00422A38);
  memset_00125858((*((s32 *) (((s8 *) D_0042838C) + 0x18))) + 0x30, 0, 0x1C);
  set_global_flag_001F35C0();
  call_sif_rpc_operation_0x21(-1);
  call_sif_rpc_operation_0x14(0);
  cleanup_audio_routes(-1);
}
