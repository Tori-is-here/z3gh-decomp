#include "m2c_prelude.h"

M2C_UNK func_00318E50();
M2C_UNK reset_additional_mode_runtime_state();
extern u8 *D_0042856C;

void func_003155D0(void) {
    D_0042856C = 0;
    reset_additional_mode_runtime_state();
    func_00318E50();
}
