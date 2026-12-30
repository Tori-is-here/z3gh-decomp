#include "m2c_prelude.h"

M2C_UNK func_00294F40();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
M2C_UNK set_global_flag_001F35C0();
extern void *D_0055EC34[];
extern void func_0029E850();

void func_0029EB20(s32 arg0)
{
    s16 temp_a0;
    temp_a0 = *((s16 *)(((s8 *)D_0055EC34[0]) + 4));
    if (temp_a0 != 3) {
        return;
    }
    set_global_flag_001F35C0();
    call_sif_rpc_operation_0x21(-1);
    call_sif_rpc_operation_0x14(0);
    cleanup_audio_routes(-1);
    func_00294F40(arg0, 0xA, &func_0029E850, 0);
}
