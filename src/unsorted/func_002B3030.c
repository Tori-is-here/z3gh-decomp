#include "m2c_prelude.h"

s32 audio_routes_all_report_state_3();
M2C_UNK set_audio_route_state();
extern void func_002B2FC0();

s32 func_002B3030(void *arg0, void *arg1)
{
    s32 *temp_s0;
    s8 *new_var;
    s32 result;
    *((void (**)())(((s8 *)arg0) + 0x10)) = &func_002B2FC0;
    temp_s0 = *((s32 **)(((s8 *)arg1) + 0x2C));
    if (*((s32 *)(((s8 *)(*((void **)arg0))) + 0xC)) == 3) {
        result = 3;
    } else {
        if (audio_routes_all_report_state_3(*temp_s0) == 0) {
            result = 3;
        } else {
            set_audio_route_state(*temp_s0, 0);
            *((M2C_UNK **)((new_var = arg0) + 0x10)) = 0;
            result = 1;
        }
    }
    return result;
}
