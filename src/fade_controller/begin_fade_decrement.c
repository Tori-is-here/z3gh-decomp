#include "m2c_prelude.h"
#include "task_callback.h"

s32 rand_001274D8();
void send_scaled_value_sif_rpc_operation_0x1d(s32 arg0, float arg1);
extern void *D_00428344;
extern s32 D_00428348;
extern s32 D_0042834C;
extern s32 D_00428358;
extern s32 D_0042835C;
extern void fade_decrement_tick();

void begin_fade_decrement(s32 arg0, s32 arg1)
{
    s32 var_a0;
    var_a0 = arg0;
    if (var_a0 == 0xB) {
        var_a0 = (rand_001274D8() & 7) + 1;
    }
    if (var_a0 != -1) {
        D_00428348 = var_a0;
    }
    D_00428358 = 0;
    if (((void *)arg1) != 0) {
        D_0042835C = arg1;
    }
    D_0042834C = 0;
    set_task_callback(D_00428344, fade_decrement_tick);
    if (D_00428348 != 0) {
        send_scaled_value_sif_rpc_operation_0x1d(0, 1.0f);
    }
}
