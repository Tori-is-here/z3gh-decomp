#include "m2c_prelude.h"

s32 rand_001274D8();
void send_scaled_value_sif_rpc_operation_0x1d(s32, float);
extern u8 *D_00428344;
extern s32 D_00428348;
extern s32 D_0042834C;
extern s32 D_00428358;
extern s32 D_0042835C;
extern void fade_increment_tick();

void begin_fade_increment(s32 arg0, s32 arg1)
{
    s32 var_a0;
    void *callback;
    u8 *task;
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
    D_0042834C = 0x3F800000;
    task = D_00428344;
    callback = (&fade_increment_tick == 0) ? (0) : (&fade_increment_tick);
    *((void **)(task + 0x1C)) = callback;
    if (D_00428348 != 0) {
        send_scaled_value_sif_rpc_operation_0x1d(0, 0.0f);
    }
}
