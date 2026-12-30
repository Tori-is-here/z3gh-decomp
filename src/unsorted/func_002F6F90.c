#include "m2c_prelude.h"

M2C_UNK func_00294F40();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
s32 register_tcb(void *fn, s32 a1, s32 a2, s32 a3, s32 a4, void *a5);
M2C_UNK set_global_flag_001F35C0();
extern s32 D_00428540;
extern u8 D_00426F98[];
extern void func_002F6CD0();
extern void func_002F6E30();

void func_002F6F90(void)
{
    set_global_flag_001F35C0();
    D_00428540 = register_tcb(&func_002F6CD0, 0, 0xA000, 2, 0x80000, D_00426F98);
    func_00294F40(D_00428540, 1, &func_002F6E30, 0);
}
