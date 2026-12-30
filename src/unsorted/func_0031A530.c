#include "m2c_prelude.h"

M2C_UNK func_001F3600();
M2C_UNK func_001F3620();
s32 is_hyper_control_transition_pending();

void func_0031A530(void *arg0)
{
    void *temp_s0;
    temp_s0 = M2C_FIELD(arg0, void **, 0x30);
    if (is_hyper_control_transition_pending() != 0) {
        return;
    }
    M2C_FIELD(temp_s0, s8 *, 0x1C) = 0xA;
    func_001F3620(6, 0);
    func_001F3600(-1, 0);
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
}
