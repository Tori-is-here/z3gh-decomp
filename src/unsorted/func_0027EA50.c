#include "m2c_prelude.h"

void func_00271910(void);
s32 audio_routes_all_report_state_0_or_5();

void func_0027EA50(u8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) (M2C_FIELD(arg0, s32 *, 0x30) + 1);
    if (audio_routes_all_report_state_0_or_5(1) & 5) {
        func_00271910();
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
